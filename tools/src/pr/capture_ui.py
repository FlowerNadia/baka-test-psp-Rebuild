"""Compile capture controls into the text portions of the original sprites."""

import json
import os
from pathlib import Path

import freetype
import numpy as np
from PIL import Image, ImageFilter

FONT = os.path.join(os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALNB.TTF")
RECTS = [(66, 16, 34, 20), (102, 36, 34, 20)]


def control_bitmap(text, width, height, palette, font_width, font_height):
    face = freetype.Face(FONT)
    face.set_char_size(font_width * 64, font_height * 64)
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Capture control must be a nonempty single line")
    glyphs = []
    pen = 0
    left = top = 0
    right = bottom = 0
    for character in text:
        if not face.get_char_index(character):
            raise ValueError("Missing capture-control glyph: " + character)
        face.load_char(character, freetype.FT_LOAD_RENDER)
        glyph = face.glyph
        bitmap = glyph.bitmap
        values = np.array(bitmap.buffer, np.uint8).reshape(
            bitmap.rows, abs(bitmap.pitch)
        )[:, : bitmap.width]
        if bitmap.pitch < 0:
            values = values[::-1]
        x, y = pen + glyph.bitmap_left, -glyph.bitmap_top
        left = min(left, x)
        top = min(top, y)
        right = max(right, x + bitmap.width)
        bottom = max(bottom, y + bitmap.rows)
        glyphs.append((x, y, values.copy()))
        pen += glyph.advance.x >> 6
    # Include the complete one-pixel outline in the fit check.
    w, h = right - left + 2, bottom - top + 2
    if w > width or h > height:
        raise ValueError("Capture control exceeds its native cell: " + text)
    fill = np.zeros((height, width), np.uint8)
    dx = (width - w) // 2 + 1 - left
    dy = (height - h) // 2 + 1 - top
    for x, y, values in glyphs:
        dest = fill[
            dy + y : dy + y + values.shape[0], dx + x : dx + x + values.shape[1]
        ]
        np.maximum(dest, values, out=dest)
    # The live capture screen can use a different CLUT. Intermediate entries
    # from the dumped palette are not neutral in every screen; these endpoints
    # are the same ones used by the working copyright footer.
    if not np.array_equal(
        palette[[0, 1, 255]], [[0, 0, 0, 0], [37, 37, 37, 255], [255, 255, 255, 255]]
    ):
        raise ValueError("Native transparent, outline or white indices changed")
    ink = np.where(fill >= 128, 255, 0).astype(np.uint8)
    edge = np.asarray(Image.fromarray(ink).filter(ImageFilter.MaxFilter(3)))
    return np.where(ink, 255, np.where(edge, 1, 0)).astype(np.uint8)


def compile_capture_controls(pixels, palette, preview="4_build/capture-controls"):
    if pixels.shape != (192, 256) or palette.shape != (256, 4):
        raise ValueError("Unsupported native capture atlas")
    spec = json.loads(Path("scripts/capture_controls.json").read_text(encoding="utf-8"))
    if [tuple(e["rect"]) for e in spec["entries"]] != RECTS:
        raise ValueError(
            "Capture control cells overlap native icons or adjacent sprites"
        )
    result = pixels.copy()
    layouts = []
    for entry in spec["entries"]:
        x, y, w, h = entry["rect"]
        text = entry["translation"]
        cell = control_bitmap(
            text, w, h, palette, spec["font_width"], spec["font_height"]
        )
        result[y : y + h, x : x + w] = cell
        layouts.append(
            dict(
                text=text,
                rect=entry["rect"],
                ink_bounds=Image.fromarray(cell).getbbox(),
            )
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        for name, (x, y, w, h) in [
            ("capture", (48, 16, 52, 20)),
            ("exit", (84, 36, 52, 20)),
        ]:
            Image.fromarray(palette[result[y : y + h, x : x + w]], "RGBA").save(
                folder / (name + ".png")
            )
        (folder / "layout.json").write_text(json.dumps(layouts, indent=2) + "\n")
    return result
