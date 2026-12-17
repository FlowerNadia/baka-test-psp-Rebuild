"""Render the full startup disclaimer into its original indexed image."""

import json
from pathlib import Path

import numpy as np
from PIL import Image

from tools.src.union.indexed_texture import swizzle, unswizzle
from tools.src.union.latin_raster import LatinRasterFont


def compile_disclaimer(
    pixels, palette, spec_path="scripts/startup_disclaimer.json", preview=None
):
    if len(pixels) != 512 * 272 or len(palette) != 1024:
        raise ValueError("Unsupported startup disclaimer texture")
    spec = json.loads(Path(spec_path).read_text(encoding="utf-8"))
    lines = spec["translation"]
    if (
        len(lines) != 2
        or len(spec["line_tops"]) != 2
        or any(not s.strip() for s in lines)
    ):
        raise ValueError("The disclaimer must contain two nonempty translated lines")
    font = LatinRasterFont(spec["font"], spec["font_size"])
    boxes = [font.getbbox(line) for line in lines]
    width = max(b[2] - b[0] for b in boxes)
    if width > spec["maximum_width"] or spec["maximum_width"] > 448:
        raise ValueError("Disclaimer width exceeds the configured or 448-pixel limit")
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if not np.array_equal(colors[255], [255] * 4):
        raise ValueError("Disclaimer background palette changed")
    source = np.frombuffer(unswizzle(pixels, 512, 272), np.uint8).reshape(272, 512)
    if np.any(colors[source[:, 480:], 3]):
        raise ValueError("Unexpected artwork in the native texture padding")
    original_ink = (colors[source, 3] > 0) & np.any(
        colors[source] != np.array([255] * 4), axis=2
    )
    allowed = np.zeros_like(original_ink)
    allowed[116:160, 96:416] = True
    if (original_ink & ~allowed).any():
        raise ValueError("Unexpected artwork outside the original Japanese disclaimer")
    result = source.copy()
    result[116:160, 96:416] = 255
    mask = Image.new("L", (512, 272))
    layout = []
    left = (480 - width) // 2
    for line, box, top in zip(lines, boxes, spec["line_tops"]):
        baseline = top + font.ascent
        if baseline + box[1] < 16 or baseline + box[3] > 256:
            raise ValueError("Disclaimer exceeds the visible screen")
        font.paint(mask, line, left - box[0], baseline)
        layout.append(
            dict(
                text=line,
                baseline=baseline,
                bounds=[
                    left,
                    baseline + box[1],
                    left + box[2] - box[0],
                    baseline + box[3],
                ],
            )
        )
    coverage = np.asarray(mask)
    gray = np.flatnonzero(
        (colors[:, 3] == 255)
        & (colors[:, 0] == colors[:, 1])
        & (colors[:, 1] == colors[:, 2])
    )
    if not len(gray):
        raise ValueError("Disclaimer has no opaque grayscale palette")
    lut = gray[
        np.abs(np.arange(256)[:, None] - colors[gray, 0].astype(int)).argmin(axis=1)
    ]
    ink = coverage > 0
    result[ink] = lut[255 - coverage[ink]]
    if preview:
        path = Path(preview)
        path.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result], "RGBA").save(path / "startup-disclaimer.png")
        (path / "layout.json").write_text(
            json.dumps(
                dict(
                    font=spec["font"],
                    font_size=spec["font_size"],
                    rasterizer="FreeType light Latin autohint",
                    lines=layout,
                ),
                indent=2,
            )
            + "\n"
        )
    return swizzle(result.tobytes(), 512, 272)
