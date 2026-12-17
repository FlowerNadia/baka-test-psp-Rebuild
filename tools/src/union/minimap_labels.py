"""Minimap captions and board button hints.

Sprites 11, 13, 20..24, 82 and 83 in bank 55 share the HUD atlas.
The Back caption uses four empty pixels beside its original cell.
"""

import json
import os
from pathlib import Path

import numpy as np
import pandas as pd
from PIL import Image, ImageDraw, ImageFont

from tools.src.text import catalog, read_eboot_translations
from tools.src.union.indexed_texture import swizzle, unswizzle

FONT = os.path.join(os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALNB.TTF")
# Source entry, atlas U/V, original source and destination width/height.
CAPTIONS = (
    (142, 394, 152, 34, 10),
    (136, 374, 58, 24, 8),
    ("turns_left", 294, 172, 46, 10),
    ("target", 340, 172, 38, 10),
    ("win_gp", 378, 172, 38, 10),
    ("minimap", 416, 172, 62, 10),
    ("view_map", 88, 336, 78, 10),
    ("confirm", 372, 162, 20, 10),
    ("back", 484, 182, 24, 10),
)


def caption_lines(entries):
    labels = json.loads(Path("scripts/minimap_labels.json").read_text(encoding="utf-8"))
    ui = catalog()
    return {
        key: (
            entries[key]
            if isinstance(key, int)
            else [
                (
                    ui[labels[key]["source_key"]]
                    if "source_key" in labels[key]
                    else labels[key]["translation"]
                )
            ]
        )
        for key, *_ in CAPTIONS
    }


def caption_masks(entries):
    # Monochrome native hinting keeps the tiny lower-case letters distinct.
    font = ImageFont.truetype(FONT, 10)
    lines_by_key = caption_lines(entries)
    masks = []
    for entry, x, y, width, height in CAPTIONS:
        lines = lines_by_key[entry]
        if len(lines) != 1 or not lines[0].strip():
            raise ValueError(
                "Minimap caption must be a nonempty single line: {}".format(entry)
            )
        text = lines[0]
        left, top, right, bottom = font.getbbox(text, anchor="ls")
        baseline = 7
        if right - left > width - 2 or top + baseline < 0 or bottom + baseline > height:
            raise ValueError("Full minimap caption exceeds its native cell: " + text)
        mask = Image.new("1", (width, height))
        ImageDraw.Draw(mask).text(
            ((width - (right - left)) // 2 - left, baseline),
            text,
            font=font,
            fill=1,
            anchor="ls",
        )
        masks.append(np.asarray(mask, dtype=np.uint8) * 255)
    return masks


def compile_minimap_labels(pixels, palettes, preview=None):
    if len(pixels) != 512 * 352 or len(palettes) != 2:
        raise ValueError("Unsupported shared minimap HUD layout")
    # Both skins share indices. These two entries are neutral in each CLUT.
    for palette in palettes:
        if palette[:4] != b"\0\0\0\0" or palette[-4:] != b"\xff" * 4:
            raise ValueError(
                "Minimap needs shared transparent and white palette entries"
            )
    entries = read_eboot_translations(
        pd.read_excel(
            "scripts/Baka__Test_Portable_Eboot_text.xlsx",
            sheet_name="ebootStrs",
            usecols="A:B",
        ),
        279,
    )
    result = (
        np.frombuffer(unswizzle(pixels, 512, 352), np.uint8).reshape(352, 512).copy()
    )
    # Sprite 16 aliases a fragment of the old View Map cell. Give sprite 82
    # a separate caption cell, preserving that fragment and its other callers.
    if result[336:346, 88:166].any():
        raise ValueError("Reserved button-hint caption cell is occupied")
    if result[182:192, 504:508].any():
        raise ValueError("Back caption extension is occupied")
    masks = caption_masks(entries)
    for (entry, x, y, width, height), mask in zip(CAPTIONS, masks):
        result[y : y + height, x : x + width] = mask
        if preview:
            path = Path(preview)
            path.mkdir(parents=True, exist_ok=True)
            name = entries[entry][0].lower() if isinstance(entry, int) else entry
            Image.fromarray(mask).save(path / ("minimap-" + name + ".png"))
    return swizzle(result.tobytes(), 512, 352)
