"""Workbook-driven badges in the native board player sidebar.

The two HUD CLUTs share one indexed plane. Keep both CLUTs and use the
original paper, shadow and red-ink indices rather than repalettizing it.
"""

import json
import os
from pathlib import Path

import numpy as np
from PIL import Image

from tools.src.text import catalog
from tools.src.union.indexed_texture import swizzle, unswizzle
from tools.src.union.latin_raster import LatinRasterFont

FONT = os.path.join(os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALN.TTF")
# key, native sprite, original UV, isolated destination UV, width
BADGES = (
    ("hud_status_buyout", 162, (320, 308), (320, 322), 31),
    ("hud_status_summon", 163, (344, 308), (352, 322), 31),
    ("hud_status_card", 165, (392, 308), (384, 322), 24),
)
HEIGHT = 12
INK = 69  # Native red/brown ramp entry; opaque in both shared CLUTs.


def badge_mask(text, width):
    font = LatinRasterFont(FONT, 9)
    left, top, right, bottom = font.getbbox(text)
    if (
        not text.strip()
        or right - left > width - 2
        or 9 + top < 1
        or 9 + bottom > HEIGHT - 1
    ):
        raise ValueError("HUD status exceeds its badge: " + text)
    mask = Image.new("L", (width, HEIGHT))
    font.paint(mask, text, (width - (right - left)) // 2 - left, 9)
    return np.asarray(mask) >= 96


def compile_hud_status(pixels, palettes, preview=None):
    if len(pixels) != 512 * 352 or len(palettes) != 2:
        raise ValueError("Unsupported shared HUD status atlas")
    colors = [np.frombuffer(p, np.uint8).reshape(256, 4) for p in palettes]
    for c in colors:
        if (
            tuple(c[0]) != (0, 0, 0, 0)
            or tuple(c[255]) != (255,) * 4
            or c[INK, 3] != 255
            or c[INK, 0] <= max(c[INK, 1:3])
        ):
            raise ValueError("HUD status paper/ink indices changed")
    result = (
        np.frombuffer(unswizzle(pixels, 512, 352), np.uint8).reshape(352, 512).copy()
    )
    text = catalog()
    for key, sprite, old_uv, (x, y), width in BADGES:
        if result[y : y + HEIGHT, x : x + width].any():
            raise ValueError("Reserved HUD status cell is occupied")
        # Retain the native badge's two edge columns and bottom shadow.
        ox, oy = old_uv
        original = result[oy : oy + HEIGHT, ox : ox + 24]
        cell = np.full((HEIGHT, width), 255, np.uint8)
        cell[:, :2] = original[:, :2]
        cell[:, -2:] = original[:, -2:]
        cell[-1, 2:-2] = original[-1, 12]
        cell[badge_mask(text[key], width)] = INK
        result[y : y + HEIGHT, x : x + width] = cell
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        for i, c in enumerate(colors):
            Image.fromarray(c[result], "RGBA").save(folder / f"atlas-clut-{i}.png")
        (folder / "layout.json").write_text(
            json.dumps(
                [
                    dict(
                        key=k,
                        sprite=s,
                        original_uv=o,
                        uv=u,
                        size=[w, HEIGHT],
                        translation=text[k],
                        right_edge=68,
                    )
                    for k, s, o, u, w in BADGES
                ],
                indent=2,
            )
            + "\n",
            encoding="utf-8",
        )
    return swizzle(result.tobytes(), 512, 352)
