"""Full battle names fitted to the original tapered VS nameplates."""

import json
from pathlib import Path

import freetype
import numpy as np
import pandas as pd
from PIL import Image, ImageFilter

from tools.src.text import FONT_PATH
from tools.src.union.indexed_texture import (
    quantize,
    read_original_pixels,
    swizzle,
    unswizzle,
)

NAME_WIDTH, NAME_HEIGHT = 60, 26
LINE_HEIGHT, LINE_STEP, FONT_SIZE = 14, 12, 10
SCREEN_X = (156, 264)
SCREEN_Y = 234
NAME_AREA = (0, 162, 61, 126)
TAIL_AREA = (172, 320, 84, 42)
# Beyond sprite 389 and its two-texel sampling gutter; two rows before STAND.
SIDE_AREA = (212, 188, 44, 100)
AREAS = (NAME_AREA, SIDE_AREA, TAIL_AREA)


def load_battle_names():
    from tools.src.text import read_eboot_translations

    entries = read_eboot_translations(
        pd.read_excel(
            "scripts/Baka__Test_Portable_Eboot_text.xlsx",
            sheet_name="ebootStrs",
            usecols="A:B",
            keep_default_na=False,
        ),
        279,
    )
    names = []
    for index in range(25, 34):
        if len(entries[index]) != 1 or not entries[index][0].strip():
            raise ValueError(
                "Battle HUD requires one nonempty name at entry %d" % index
            )
        names.append(entries[index][0])
    return names


def word_ink(text):
    """10px Rodin with a shared baseline and the original blue outline."""
    face = freetype.Face(FONT_PATH)
    face.set_pixel_sizes(0, FONT_SIZE)
    glyphs = []
    pen = 0
    left = 0
    right = 0
    for character in text:
        if not face.get_char_index(character):
            raise ValueError("Battle font lacks " + repr(character))
        face.load_char(character)
        bitmap = face.glyph.bitmap
        pixels = np.asarray(bitmap.buffer, np.uint8).reshape(
            bitmap.rows, abs(bitmap.pitch)
        )[:, : bitmap.width]
        if bitmap.pitch < 0:
            pixels = pixels[::-1]
        x = pen + face.glyph.bitmap_left
        y = 10 - face.glyph.bitmap_top
        left = min(left, x)
        right = max(right, x + bitmap.width)
        glyphs.append((x, y, pixels))
        pen += face.glyph.advance.x >> 6
    width = max(right, pen) - left
    if width > NAME_WIDTH - 4:
        raise ValueError("Battle word exceeds the plate width: " + text)
    coverage = np.zeros((LINE_HEIGHT, NAME_WIDTH), np.uint8)
    origin = (NAME_WIDTH - width) // 2 - left
    for x, y, pixels in glyphs:
        if not pixels.size:
            continue
        x += origin
        h, w = pixels.shape
        if x < 1 or x + w > NAME_WIDTH - 1 or y < 1 or y + h > LINE_HEIGHT - 1:
            raise ValueError("Battle word crosses its glyph margin: " + text)
        np.maximum(
            coverage[y : y + h, x : x + w], pixels, out=coverage[y : y + h, x : x + w]
        )
    alpha = Image.fromarray(coverage)
    outline = Image.new("RGBA", (NAME_WIDTH, LINE_HEIGHT), (26, 44, 78, 0))
    outline.putalpha(alpha.filter(ImageFilter.MaxFilter(3)))
    ink = Image.new("RGBA", (NAME_WIDTH, LINE_HEIGHT), "white")
    ink.putalpha(alpha)
    result = np.asarray(Image.alpha_composite(outline, ink))
    if result[0, :, 3].any() or result[-1, :, 3].any():
        raise ValueError("Battle word lacks vertical sampling gutters")
    return result


def name_ink(text):
    words = text.split()
    if len(words) != 2 or " ".join(words) != text:
        raise ValueError("Battle name must contain two words separated by one space: " + text)
    image = Image.new("RGBA", (NAME_WIDTH, NAME_HEIGHT))
    for i, word in enumerate(words):
        image.alpha_composite(Image.fromarray(word_ink(word)), (0, i * LINE_STEP))
    return np.asarray(image)


def plan_battle_names(names=None):
    names = load_battle_names() if names is None else names
    if len(names) != 9:
        raise ValueError("Expected all nine battle characters")
    words = {}
    for name in names:
        name_ink(name)
        for word in name.split():
            if word in words:
                continue
            rgba = word_ink(word)
            xx = np.nonzero(rgba[:, :, 3])[1]
            start, end = int(xx.min()) - 1, int(xx.max()) + 2
            if start < 0 or end > NAME_WIDTH:
                raise ValueError("Battle word lacks side sampling gutters: " + word)
            words[word] = dict(text=word, crop=rgba[:, start:end], center_offset=start)
    used = [[0] * (h // LINE_HEIGHT) for x, y, w, h in AREAS]
    for word in sorted(words, key=lambda word: (-words[word]["crop"].shape[1], word)):
        item = words[word]
        width = item["crop"].shape[1]
        for area, shelves in zip(AREAS, used):
            x, y, w, h = area
            slot = next(
                (i for i, occupied in enumerate(shelves) if occupied + width <= w), None
            )
            if slot is not None:
                item["uv"] = (x + shelves[slot], y + slot * LINE_HEIGHT)
                shelves[slot] += width
                break
        else:
            raise ValueError("Battle words exceed the available atlas regions")
    return [
        dict(
            text=name, rgba=name_ink(name), lines=[words[word] for word in name.split()]
        )
        for name in names
    ]


def generate_battle_name_layout(path="tools/src/eboot/battle_name_layout.inc"):
    lines = ["; Generated by tools/src/union/battle_names.py"]
    for row in plan_battle_names():
        for line in row["lines"]:
            u, v = line["uv"]
            lines.append(
                "    .dh %d,%d,%d,%d"
                % (u, v, line["crop"].shape[1], line["center_offset"])
            )
    Path(path).write_text("\n".join(lines) + "\n", encoding="utf-8")


def validate_nameplate_ink(original, metadata, names=None):
    """Check every outline pixel against the actual tapered backdrop fill."""
    info = metadata["content"]["pixel"][0]
    p = metadata["content"]["pallete"][0]
    raw = read_original_pixels(original, info)
    backdrop = np.frombuffer(unswizzle(raw, 512, 272), np.uint8).reshape(272, 512)
    colors = np.frombuffer(
        original[p["offset"] : p["offset"] + p["size"]], np.uint8
    ).reshape(256, 4)
    backdrop = colors[backdrop]
    bounds = {}
    for y in range(235, 260):
        same = np.all(backdrop[y, 120:360] == backdrop[y, 190], axis=1)
        xs = np.nonzero(same)[0] + 120
        if not len(xs):
            raise ValueError("Native battle nameplate fill changed")
        bounds[y] = (int(xs.min()), int(xs.max()) + 1)
    for row in plan_battle_names(names):
        yy, xx = np.nonzero(row["rgba"][:, :, 3])
        for side, x in enumerate(SCREEN_X):
            for sy, sx in zip(yy + SCREEN_Y, xx + x):
                if sy not in bounds:
                    raise ValueError(
                        "Battle name crosses the plate vertically: " + row["text"]
                    )
                left, right = bounds[sy]
                if not left + 2 <= sx < right - 2 or not np.array_equal(
                    backdrop[sy, sx], backdrop[sy, 190]
                ):
                    raise ValueError(
                        "Battle name crosses the tapered plate: " + row["text"]
                    )
                if (side == 0 and sx >= 220) or (side == 1 and sx < 260):
                    raise ValueError(
                        "Battle name crosses the VS gutter: " + row["text"]
                    )
    return bounds


def compile_battle_names(pixels, palette, names=None, preview=None):
    rows = plan_battle_names(names)
    source = np.frombuffer(unswizzle(pixels, 256, 368), np.uint8).reshape(368, 256)
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if colors[0, 3] != 0:
        raise ValueError("Native battle transparent index changed")
    if colors[source[162:288, 61], 3].any():
        raise ValueError("Battle ATTACK sampling gutter is occupied")
    for x, y, w, h in (SIDE_AREA, TAIL_AREA):
        if colors[source[y : y + h, x : x + w], 3].any():
            raise ValueError("Reserved battle word region is occupied")
    result = source.copy()
    x, y, w, h = NAME_AREA
    result[y : y + h, x : x + w] = 0
    report = []
    contact = Image.new("RGBA", (NAME_WIDTH * 3, NAME_HEIGHT * 3), "#264578")
    for index, row in enumerate(rows):
        for line in row["lines"]:
            u, v = line["uv"]
            rgba = line["crop"]
            indexed = quantize(rgba, palette)
            indexed[rgba[:, :, 3] == 0] = 0
            result[v : v + LINE_HEIGHT, u : u + indexed.shape[1]] = indexed
        report.append(
            dict(
                character=index,
                eboot_entry=25 + index,
                text=row["text"],
                lines=[
                    dict(
                        text=line["text"],
                        uv=line["uv"],
                        width=line["crop"].shape[1],
                        center_offset=line["center_offset"],
                    )
                    for line in row["lines"]
                ],
                cell=[NAME_WIDTH, NAME_HEIGHT],
                font_size=FONT_SIZE,
                baselines=[10, 22],
                screen_x=SCREEN_X,
                screen_y=SCREEN_Y,
            )
        )
        full = quantize(row["rgba"], palette)
        full[row["rgba"][:, :, 3] == 0] = 0
        contact.alpha_composite(
            Image.fromarray(colors[full]),
            ((index % 3) * NAME_WIDTH, (index // 3) * NAME_HEIGHT),
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result]).save(folder / "battle-atlas.png")
        contact.resize((720, 312), Image.Resampling.NEAREST).save(
            folder / "all-names.png"
        )
        (folder / "names.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
        )
    return swizzle(result.tobytes(), 256, 368)
