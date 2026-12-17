"""Compile the participant-count suffix from the authoritative UI worksheet."""

import json
from pathlib import Path

import freetype
import numpy as np
from PIL import Image, ImageFilter

from tools.src.text import FONT_PATH, catalog
from tools.src.union.indexed_texture import quantize, swizzle, unswizzle

CELLS = [("setup_player_count_unit", 464, 204)]
WIDTH, HEIGHT = 48, 18


def suffix_rgba(text):
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Player counter suffix must be a nonempty single line")
    face = freetype.Face(FONT_PATH)
    face.set_char_size(11 * 64, 14 * 64)
    glyphs = []
    pen = 0
    left = 0
    right = 0
    for character in text:
        if not face.get_char_index(character):
            raise ValueError("Player counter font lacks " + repr(character))
        face.load_char(character)
        bitmap = face.glyph.bitmap
        pixels = np.asarray(bitmap.buffer, np.uint8).reshape(
            bitmap.rows, abs(bitmap.pitch)
        )[:, : bitmap.width]
        if bitmap.pitch < 0:
            pixels = pixels[::-1]
        x = pen + face.glyph.bitmap_left
        y = 13 - face.glyph.bitmap_top
        glyphs.append((x, y, pixels))
        left = min(left, x)
        right = max(right, x + bitmap.width)
        pen += face.glyph.advance.x >> 6
    width = max(right, pen) - left
    if width > WIDTH - 4:
        raise ValueError(
            "Player counter suffix exceeds the selector width: " + text
        )
    mask = np.zeros((HEIGHT, WIDTH), np.uint8)
    origin = (WIDTH - width) // 2 - left
    for x, y, pixels in glyphs:
        if not pixels.size:
            continue
        x += origin
        h, w = pixels.shape
        if x < 2 or x + w > WIDTH - 2 or y < 2 or y + h > HEIGHT - 2:
            raise ValueError(
                "Player counter glyph or outline crosses its clear gutter: " + text
            )
        np.maximum(mask[y : y + h, x : x + w], pixels, out=mask[y : y + h, x : x + w])
    alpha = Image.fromarray(mask)
    edge = alpha.filter(ImageFilter.MaxFilter(3))
    outline = Image.new("RGBA", (WIDTH, HEIGHT), (37, 37, 37, 0))
    outline.putalpha(edge)
    ink = Image.new("RGBA", (WIDTH, HEIGHT), "white")
    ink.putalpha(alpha)
    result = np.asarray(Image.alpha_composite(outline, ink))
    if (
        result[0, :, 3].any()
        or result[-1, :, 3].any()
        or result[:, 0, 3].any()
        or result[:, -1, 3].any()
    ):
        raise ValueError("Player counter outline crosses a sampling gutter")
    return result


def plan_player_suffix():
    text = catalog()
    return [
        dict(key=key, text=text[key], uv=(x, y), rgba=suffix_rgba(text[key]))
        for key, x, y in CELLS
    ]


def generate_player_count_layout(path="tools/src/eboot/player_count_layout.inc"):
    rows = plan_player_suffix()
    lines = ["; Generated from UI additions: U,V,width,height."]
    for row in rows:
        lines.append("    .dh %d,%d,48,18" % row["uv"])
    Path(path).write_text("\n".join(lines) + "\n", encoding="utf-8")


def compile_player_suffix(pixels, palette, preview=None):
    if len(pixels) != 512 * 224 or len(palette) != 1024:
        raise ValueError("Unsupported player-count atlas")
    source = np.frombuffer(unswizzle(pixels, 512, 224), np.uint8).reshape(224, 512)
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if colors[0, 3] != 0:
        raise ValueError("Player-counter transparent index changed")
    result = source.copy()
    report = []
    for row in plan_player_suffix():
        x, y = row["uv"]
        rgba = row["rgba"]
        if colors[source[y : y + HEIGHT, x : x + WIDTH], 3].any():
            raise ValueError("Reserved player-counter cell is occupied: " + row["key"])
        indices = quantize(rgba, palette)
        indices[rgba[:, :, 3] == 0] = 0
        result[y : y + HEIGHT, x : x + WIDTH] = indices
        report.append(
            dict(
                key=row["key"],
                text=row["text"],
                uv=row["uv"],
                size=[WIDTH, HEIGHT],
                font=[11, 14],
                baseline=13,
            )
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result]).save(folder / "atlas.png")
        for row in report:
            x, y = row["uv"]
            Image.fromarray(colors[result[y : y + HEIGHT, x : x + WIDTH]]).resize(
                (192, 72), Image.Resampling.NEAREST
            ).save(folder / (row["key"] + ".png"))
        (folder / "layout.json").write_text(json.dumps(report, indent=2) + "\n")
    return swizzle(result.tobytes(), 512, 224)
