"""Workbook-driven native Free Play end-condition captions."""

import json
from pathlib import Path

import numpy as np
from PIL import Image

from tools.src.pr.resident_ui import FONT
from tools.src.text import catalog
from tools.src.union.indexed_texture import (
    quantize,
    read_original_pixels,
    require_gutter,
    swizzle,
    unswizzle,
)
from tools.src.union.latin_raster import LatinRasterFont

WIDTH, HEIGHT = 46, 14
LABELS = [
    ("setup_turn_limit_label", 142, 314, 190),
    ("setup_gp_limit_label", 143, 314, 204),
]


def extract_setup_parameters(output="1_extracted/ui/setup-parameters"):
    import pandas as pd

    rows = pd.read_excel(
        "scripts/Baka__Test_Portable_Eboot_text.xlsx",
        sheet_name="UI additions",
        usecols="A:C",
    )
    rows = {row[0]: row[1:] for row in rows.itertuples(index=False, name=None)}
    meta = json.loads(Path("2_translated/cgs/01157.json").read_text())["content"]
    original = Path("1_extracted/union/01157.bin").read_bytes()
    p = meta["pallete"][1]
    palette = original[p["offset"] : p["offset"] + p["size"]]
    pixels = np.frombuffer(
        unswizzle(read_original_pixels(original, meta["pixel"][1]), 512, 224), np.uint8
    ).reshape(224, 512)
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    folder = Path(output)
    folder.mkdir(parents=True, exist_ok=True)
    report = []
    for key, sprite, x, y in LABELS:
        Image.fromarray(colors[pixels[y : y + HEIGHT, x : x + WIDTH]]).save(
            folder / f"original-{sprite}.png"
        )
        report.append(
            dict(
                key=key,
                japanese=rows[key][0],
                translation=rows[key][1],
                union_member=1157,
                texture=2,
                sprite=sprite,
                uv=[x, y],
                size=[WIDTH, HEIGHT],
            )
        )
    (folder / "text-and-layout.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )


def caption_mask(text):
    if not isinstance(text, str) or not text.strip() or "\n" in text or "\r" in text:
        raise ValueError("Setup caption must be a nonempty single line")
    face = LatinRasterFont(FONT, 14)
    left, top, right, bottom = face.getbbox(text)
    if right - left > WIDTH - 4 or bottom - top > HEIGHT - 2:
        raise ValueError("Setup caption exceeds its native sprite: " + text)
    image = Image.new("L", (WIDTH, HEIGHT))
    face.paint(
        image,
        text,
        (WIDTH - (right - left)) // 2 - left,
        (HEIGHT - (bottom - top)) // 2 - top,
    )
    mask = np.asarray(image)
    require_gutter(mask, "Setup caption crosses its transparent sampling gutter")
    return mask


def compile_setup_parameters(pixels, palette, preview=None):
    if len(pixels) != 512 * 224 or len(palette) != 1024:
        raise ValueError("Unsupported setup caption atlas")
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if colors[0, 3] != 0:
        raise ValueError("Setup caption transparent palette index changed")
    text = catalog()
    result = (
        np.frombuffer(unswizzle(pixels, 512, 224), np.uint8).reshape(224, 512).copy()
    )
    report = []
    for key, sprite, x, y in LABELS:
        mask = caption_mask(text[key])
        rgba = np.full((HEIGHT, WIDTH, 4), 255, np.uint8)
        rgba[:, :, 3] = mask
        indices = quantize(rgba, palette)
        indices[mask == 0] = 0
        result[y : y + HEIGHT, x : x + WIDTH] = indices
        report.append(
            dict(
                key=key,
                translation=text[key],
                sprite=sprite,
                uv=[x, y],
                size=[WIDTH, HEIGHT],
                font_size=14,
            )
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result]).save(folder / "atlas.png")
        for row in report:
            x, y = row["uv"]
            Image.fromarray(colors[result[y : y + HEIGHT, x : x + WIDTH]]).save(
                folder / (row["key"] + ".png")
            )
        (folder / "layout.json").write_text(
            json.dumps(report, indent=2) + "\n", encoding="utf-8"
        )
    return swizzle(result.tobytes(), 512, 224)
