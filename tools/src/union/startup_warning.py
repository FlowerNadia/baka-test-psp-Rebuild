"""Extract and rebuild the startup copyright warning from its spreadsheet rows."""

import hashlib
import json
from pathlib import Path

import numpy as np
import pandas as pd
from PIL import Image

from tools.src.union.indexed_texture import swizzle, unswizzle
from tools.src.union.latin_raster import LatinRasterFont


def warning_source(spec):
    rows = pd.read_excel(spec["workbook"], sheet_name=spec["sheet"], usecols="A:C")
    found = {}
    for key, original, translation in rows.itertuples(index=False, name=None):
        if key not in spec["ids"]:
            continue
        if key in found or not all(
            isinstance(v, str) and v.strip() for v in [original, translation]
        ):
            raise ValueError("Missing or duplicate startup warning source: " + str(key))
        found[key] = {"id": key, "original": original, "translation": translation}
    if set(found) != set(spec["ids"]):
        raise ValueError("Startup warning spreadsheet entries are incomplete")
    return [found[key] for key in spec["ids"]]


def wrap_warning(text, font, width):
    lines = []
    line = ""
    for word in text.split():
        box = font.getbbox(word)
        if box[2] - box[0] > width:
            raise ValueError(
                "Warning word exceeds the line width: " + word
            )
        candidate = (line + " " + word).strip()
        box = font.getbbox(candidate)
        if line and box[2] - box[0] > width:
            lines.append(line)
            line = word
        else:
            line = candidate
    if line:
        lines.append(line)
    if not lines or " ".join(lines).split() != text.split():
        raise ValueError("Warning wording changed while wrapping")
    return lines


def compile_warning(
    pixels, palette, spec_path="scripts/startup_warning.json", preview=None
):
    if len(pixels) != 512 * 272 or len(palette) != 1024:
        raise ValueError("Unsupported startup warning texture")
    spec = json.loads(Path(spec_path).read_text(encoding="utf-8"))
    entries = warning_source(spec)
    font = LatinRasterFont(spec["font"], spec["font_size"])
    width = spec["maximum_width"]
    if not 1 <= width <= 448:
        raise ValueError("Warning width exceeds the native screen margins")
    heading, body, closing = [e["translation"] for e in entries]
    body_lines = wrap_warning(body, font, width)
    if any(
        "\n" in s or font.getbbox(s)[2] - font.getbbox(s)[0] > width
        for s in [heading, closing]
    ):
        raise ValueError(
            "Warning heading or closing exceeds the line width"
        )
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if not np.array_equal(colors[255], [255] * 4):
        raise ValueError("Original warning background changed")
    source = np.frombuffer(unswizzle(pixels, 512, 272), np.uint8).reshape(272, 512)
    if colors[source[:, 480:], 3].any():
        raise ValueError("Unexpected artwork in warning texture padding")
    ink = (colors[source, 3] > 0) & np.any(colors[source, :3] != 255, axis=2)
    allowed = np.zeros_like(ink)
    allowed[76:204, 20:452] = True
    if (ink & ~allowed).any():
        raise ValueError("Unexpected artwork outside original warning text")
    result = source.copy()
    result[76:204, 20:452] = 255
    mask = Image.new("L", (512, 272))
    layout = []
    body_boxes = [font.getbbox(line) for line in body_lines]
    body_left = (480 - max(b[2] - b[0] for b in body_boxes)) // 2

    def put(text, x, top):
        box = font.getbbox(text)
        w = box[2] - box[0]
        baseline = top + font.ascent
        if x < 16 or x + w > 464 or baseline + box[1] < 16 or baseline + box[3] > 248:
            raise ValueError("Warning text exceeds the screen margins")
        font.paint(mask, text, x - box[0], baseline)
        layout.append(
            {
                "text": text,
                "baseline": baseline,
                "bounds": [x, baseline + box[1], x + w, baseline + box[3]],
            }
        )

    put(
        heading,
        (480 - (font.getbbox(heading)[2] - font.getbbox(heading)[0])) // 2,
        spec["heading_top"],
    )
    for i, line in enumerate(body_lines):
        put(line, body_left, spec["body_top"] + i * spec["row_step"])
    close_top = layout[-1]["bounds"][3] + spec["closing_gap"]
    put(
        closing,
        (480 - (font.getbbox(closing)[2] - font.getbbox(closing)[0])) // 2,
        close_top,
    )
    gray = np.flatnonzero(
        (colors[:, 3] == 255)
        & (colors[:, 0] == colors[:, 1])
        & (colors[:, 1] == colors[:, 2])
    )
    if not len(gray):
        raise ValueError("Warning palette has no opaque grayscale entries")
    lut = gray[
        np.abs(np.arange(256)[:, None] - colors[gray, 0].astype(int)).argmin(axis=1)
    ]
    coverage = np.asarray(mask)
    paint = coverage > 0
    result[paint] = lut[255 - coverage[paint]]
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[source], "RGBA").save(folder / "original.png")
        Image.fromarray(colors[result], "RGBA").save(folder / "translated.png")
        report = dict(
            asset=spec["asset"],
            workbook=spec["workbook"],
            sheet=spec["sheet"],
            entries=entries,
            original_pixel_sha256=hashlib.sha256(pixels).hexdigest(),
            palette_sha256=hashlib.sha256(palette).hexdigest(),
            font=spec["font"],
            font_size=spec["font_size"],
            rasterizer="FreeType light Latin autohint",
            lines=layout,
            native_size=[512, 272],
            visible_size=[480, 272],
        )
        (folder / "extracted-text-and-layout.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
        )
    return swizzle(result.tobytes(), 512, 272)


def extract_warning(output="1_extracted/ui/startup-warning"):
    from tools.src.union.indexed_texture import read_original_pixels

    blob = Path("1_extracted/union/01104.bin").read_bytes()
    meta = json.loads(Path("1_extracted/cgs/01104.json").read_text())
    pixels = read_original_pixels(blob, meta["content"]["pixel"][0])
    p = meta["content"]["pallete"][0]
    palette = blob[p["offset"] : p["offset"] + p["size"]]
    compile_warning(pixels, palette, preview=output)


if __name__ == "__main__":
    extract_warning()
