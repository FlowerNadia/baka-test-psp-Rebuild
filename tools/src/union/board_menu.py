"""Compile menu labels within the native HUD's fixed sprite cells."""

import json
import os
from pathlib import Path

import freetype
import numpy as np
from PIL import Image, ImageDraw, ImageFont

from tools.src.union.indexed_texture import swizzle, unswizzle

FONT = os.path.join(os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALNB.TTF")
BODY_RECT = (130, 36, 68, 132)
HEADING_RECT = (448, 182, 36, 10)
CHOICE_RECTS = [(226 + 56 * i, 130, 56, 12) for i in range(5)]


def menu_mask(text, width, height, size, baseline):
    face = freetype.Face(FONT)
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Menu label must be a nonempty single line")
    if any(not face.get_char_index(c) for c in text):
        raise ValueError("Menu font is missing a translated character")
    font = ImageFont.truetype(FONT, size)
    left, top, right, bottom = font.getbbox(text, anchor="ls")
    if right - left > width - 6 or baseline + top < 0 or baseline + bottom > height:
        raise ValueError("Menu label exceeds its native cell: " + text)
    image = Image.new("1", (width, height))
    ImageDraw.Draw(image).text(
        ((width - (right - left)) // 2 - left, baseline),
        text,
        font=font,
        fill=1,
        anchor="ls",
    )
    return np.asarray(image, np.uint8) * 255


def compile_board_menu(pixels, palettes, preview=None):
    if len(pixels) != 512 * 352 or len(palettes) != 2:
        raise ValueError("Unsupported shared board menu atlas")
    for palette in palettes:
        if palette[:4] != bytes(4) or palette[-4:] != bytes([255] * 4):
            raise ValueError("Menu needs neutral shared HUD palette entries")
    spec = json.loads(Path("scripts/board_menu.json").read_text(encoding="utf-8"))
    if len(spec["entries"]) != 11:
        raise ValueError("Native menu requires all eleven action labels")
    result = (
        np.frombuffer(unswizzle(pixels, 512, 352), np.uint8).reshape(352, 512).copy()
    )
    for i, entry in enumerate(spec["entries"]):
        result[36 + i * 12 : 48 + i * 12, 130:198] = menu_mask(
            entry["translation"], 68, 12, 11, 9
        )
    x, y, w, h = HEADING_RECT
    result[y : y + h, x : x + w] = menu_mask(
        spec["heading"]["translation"], w, h, 10, 7
    )
    if len(spec["choices"]) != 5:
        raise ValueError("Native board requires five shared choice labels")
    for entry, (x, y, w, h) in zip(spec["choices"], CHOICE_RECTS):
        result[y : y + h, x : x + w] = menu_mask(entry["translation"], w, h, 11, 9)
    if preview:
        path = Path(preview)
        path.mkdir(parents=True, exist_ok=True)
        for i, (palette, name) in enumerate(zip(palettes, ["blue", "gray"])):
            colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
            Image.fromarray(colors[result], "RGBA").save(
                path / ("board-menu-" + name + ".png")
            )
        Image.fromarray(result[36:168, 130:198]).save(path / "board-menu-labels.png")
        for palette, name in zip(palettes, ["blue", "gray"]):
            colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
            Image.fromarray(colors[result[130:142, 226:506]], "RGBA").save(
                path / ("choices-" + name + ".png")
            )
    return swizzle(result.tobytes(), 512, 352)
