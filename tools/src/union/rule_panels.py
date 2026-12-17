"""Prologue rules rendered from the translation workbook."""

import json
from pathlib import Path

import numpy as np
from PIL import Image

from tools.src.pr.resident_ui import FONT
from tools.src.text import catalog
from tools.src.union.indexed_texture import swizzle, unswizzle
from tools.src.union.latin_raster import LatinRasterFont


def wrap_rules(text, face, width):
    lines, line = [], ""
    for word in text.split():
        trial = (line + " " + word).strip()
        if face.getbbox(trial)[2] - face.getbbox(trial)[0] > width:
            if not line:
                raise ValueError("Rule word exceeds the panel width: " + word)
            lines.append(line)
            line = word
        else:
            line = trial
    if line:
        lines.append(line)
    if " ".join(lines).split() != text.split():
        raise ValueError("Rule wrapping changed wording")
    return lines


def compile_rule_panel(pixels, palette, resource, preview=None):
    spec = json.loads(Path("scripts/prologue_rule_panels.json").read_text())
    text = catalog()
    if len(pixels) != 512 * 272 or len(palette) != 1024:
        raise ValueError("Unexpected prologue rule-panel layout")
    source = np.frombuffer(unswizzle(pixels, 512, 272), np.uint8).reshape(272, 512)
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    background = int(np.bincount(source[:, :480].ravel(), minlength=256).argmax())
    if not np.array_equal(
        colors[background], [179, 179, 179, 255]
    ) or not np.array_equal(colors[1], [0, 0, 0, 255]):
        raise ValueError("Native rule-panel background/ink palette changed")
    face = LatinRasterFont(FONT, spec["font_size"])
    mask = Image.new("L", (480, 272))
    y, report = spec["top"], []
    for key in spec["panels"][str(resource)]:
        value = text[key]
        if not isinstance(value, str) or not value.strip():
            raise ValueError("Missing full rule translation: " + key)
        lines = wrap_rules(value, face, spec["width"])
        for line in lines:
            if y + spec["line_step"] > 260:
                raise ValueError("Full prologue rule needs paging, not truncation")
            face.paint(mask, line, spec["left"], y + face.ascent)
            y += spec["line_step"]
        y += spec["paragraph_gap"]
        report.append(dict(key=key, text=value, lines=lines))
    coverage = np.asarray(mask)
    # Preserve the native opaque gray paper; use its existing grayscale ramp.
    gray = np.flatnonzero(
        (colors[:, 0] == colors[:, 1])
        & (colors[:, 1] == colors[:, 2])
        & (colors[:, 3] == 255)
    )
    desired = 179 * (1 - coverage.astype(float) / 255)
    indexed = gray[np.abs(desired[:, :, None] - colors[gray, 0]).argmin(axis=2)]
    result = source.copy()
    result[:, :480] = indexed
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result]).save(folder / ("rules-%d.png" % resource))
        (folder / ("rules-%d.json" % resource)).write_text(
            json.dumps(report, indent=2) + "\n"
        )
    return swizzle(result.astype(np.uint8).tobytes(), 512, 272)
