"""Compile the six map-overview labels without touching their colored markers."""

import json
from pathlib import Path

import freetype
import numpy as np
from PIL import Image

from tools.src.text import FONT_PATH, catalog
from tools.src.union.indexed_texture import quantize, swizzle, unswizzle

KEYS = [
    "map_legend_" + key
    for key in ["start", "checkpoint", "jump", "skip", "card", "forced_move"]
]
REGION = (380, 112, 80, 60)
CELL_HEIGHT = 12


def legend_mask(text):
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Map legend label must be a nonempty single line")
    face = freetype.Face(FONT_PATH)
    face.set_char_size(8 * 64, 10 * 64)
    glyphs = []
    pen = 0
    left = 0
    right = 0
    for character in text:
        if not face.get_char_index(character):
            raise ValueError("Map legend font lacks " + repr(character))
        face.load_char(character)
        b = face.glyph.bitmap
        pixels = np.asarray(b.buffer, np.uint8).reshape(b.rows, abs(b.pitch))[
            :, : b.width
        ]
        if b.pitch < 0:
            pixels = pixels[::-1]
        x = pen + face.glyph.bitmap_left
        y = 9 - face.glyph.bitmap_top
        glyphs.append((x, y, pixels))
        left = min(left, x)
        right = max(right, x + b.width)
        pen += face.glyph.advance.x >> 6
    width = max(right, pen) - left + 2
    if width > 80:
        raise ValueError("Map legend label exceeds its text area: " + text)
    mask = np.zeros((CELL_HEIGHT, width), np.uint8)
    for x, y, pixels in glyphs:
        if not pixels.size:
            continue
        x += 1 - left
        h, w = pixels.shape
        if x < 1 or x + w > width - 1 or y < 1 or y + h > 11:
            raise ValueError("Map legend glyph crosses its sampling margin")
        np.maximum(mask[y : y + h, x : x + w], pixels, out=mask[y : y + h, x : x + w])
    if mask[0].any() or mask[-1].any():
        raise ValueError("Map legend descenders cross a cell boundary")
    return mask


def plan_map_legend(text=None):
    text = catalog() if text is None else text
    rows = [dict(key=key, text=text[key], mask=legend_mask(text[key])) for key in KEYS]
    # Preserve the original default Start sprite's complete source row. Pack
    # the five other labels into the remaining four rows without a font change.
    rows[0]["uv"] = (380, 112)
    used = [80, 0, 0, 0, 0]
    for i in sorted(range(1, 6), key=lambda i: (-rows[i]["mask"].shape[1], i)):
        width = rows[i]["mask"].shape[1]
        for line in range(1, 5):
            if used[line] + width <= 80:
                rows[i]["uv"] = (380 + used[line], 112 + line * 12)
                used[line] += width
                break
        else:
            raise ValueError(
                "Map legend labels exceed the native texture area"
            )
    return rows


def generate_map_legend_layout(path="tools/src/eboot/map_legend_layout.inc"):
    lines = ["; Generated from UI additions; U, V, width, height."]
    for row in plan_map_legend():
        u, v = row["uv"]
        lines.append("    .dh %d,%d,%d,12" % (u, v, row["mask"].shape[1]))
    Path(path).write_text("\n".join(lines) + "\n", encoding="utf-8")


def compile_map_legend(pixels, palette, preview=None):
    if len(pixels) != 512 * 224 or len(palette) != 1024:
        raise ValueError("Unsupported map legend atlas")
    result = (
        np.frombuffer(unswizzle(pixels, 512, 224), np.uint8).reshape(224, 512).copy()
    )
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if colors[0, 3] != 0:
        raise ValueError("Map legend transparent palette index changed")
    rows = plan_map_legend()
    x, y, w, h = REGION
    result[y : y + h, x : x + w] = 0
    report = []
    contact = Image.new("RGBA", (100, 6 * 18), (29, 49, 103, 255))
    for i, row in enumerate(rows):
        mask = row["mask"]
        rgba = np.full((*mask.shape, 4), 255, np.uint8)
        rgba[:, :, 3] = mask
        indices = quantize(rgba, palette)
        indices[mask == 0] = 0
        u, v = row["uv"]
        result[v : v + 12, u : u + mask.shape[1]] = indices
        contact.alpha_composite(Image.fromarray(colors[indices]), (1, i * 18 + 2))
        report.append(
            dict(
                key=row["key"],
                text=row["text"],
                uv=row["uv"],
                size=[mask.shape[1], 12],
                baseline=9,
            )
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result]).save(folder / "atlas.png")
        contact.resize((400, 432), Image.Resampling.NEAREST).save(folder / "labels.png")
        (folder / "labels.json").write_text(json.dumps(report, indent=2) + "\n")
    return swizzle(result.tobytes(), 512, 224)
