"""Editable board movement text and checkpoint labels."""

import os
import re
from pathlib import Path

import freetype
import numpy as np
import pandas as pd
from PIL import Image, ImageDraw, ImageFont

from tools.src.text import catalog, read_eboot_translations
from tools.src.union.indexed_texture import quantize, swizzle, unswizzle

FONT = "tools/src/eboot/FOT-RodinWanpaku Pro EB.otf"
SIGN_FONT = os.path.join(os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALNB.TTF")
SUBJECT_FONT = os.path.join(
    os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALBD.TTF"
)
CELL_W, CELL_H = 128, 42
SUBJECT_ATLAS_W, SUBJECT_ATLAS_H = 512, 256
SUBJECT_FONT_SIZE, SUBJECT_LINE_STEP = 12, 12


def load_subjects():
    entries = read_eboot_translations(
        pd.read_excel(
            "scripts/Baka__Test_Portable_Eboot_text.xlsx",
            sheet_name="ebootStrs",
            usecols="A:B",
        ),
        279,
    )
    result = []
    for index in range(175, 198):
        if len(entries[index]) != 1:
            raise ValueError("Checkpoint label requires a school and a subject")
        match = re.fullmatch(r"【([^・]+)・([^】]+)】", entries[index][0])
        if match is None:
            raise ValueError(
                "Invalid checkpoint school/subject source at {}".format(index)
            )
        result.append(match.groups())
    return result


def outlined_text(lines, width, height, font_size, step, stroke=0.65):
    """Supersample glyphs and reject clipping."""
    scale = 4
    face = freetype.Face(FONT)
    if any(
        not face.get_char_index(c) for line in lines for c in line if not c.isspace()
    ):
        raise ValueError("Board font lacks a translated character")
    font = ImageFont.truetype(FONT, round(font_size * scale))
    rgba = Image.new("RGBA", (width * scale, height * scale))
    draw = ImageDraw.Draw(rgba)
    for index, line in enumerate(lines):
        box = font.getbbox(line, stroke_width=round(stroke * scale))
        w, h = box[2] - box[0], box[3] - box[1]
        if w > (width - 2) * scale or h > step * scale:
            raise ValueError("Board label exceeds its text area: " + line)
        x = (width * scale - w) // 2 - box[0]
        y = round(index * step * scale) + (round(step * scale) - h) // 2 - box[1]
        if y + box[3] > height * scale:
            raise ValueError("Board label exceeds its cell")
        draw.text(
            (x, y),
            line,
            font=font,
            fill="white",
            stroke_width=round(stroke * scale),
            stroke_fill=(78, 78, 78, 255),
        )
    return np.asarray(rgba.resize((width, height), Image.Resampling.LANCZOS))


def subject_lines(school, subject):
    font = ImageFont.truetype(SUBJECT_FONT, SUBJECT_FONT_SIZE)
    lines, current = [school], ""
    for word in subject.split():
        candidate = (current + " " + word).strip()
        if font.getlength(candidate) > CELL_W - 16:
            if not current:
                raise ValueError("A checkpoint subject word cannot fit")
            lines.append(current)
            current = word
        else:
            current = candidate
    if current:
        lines.append(current)
    if len(lines) > 3 or " ".join(lines[1:]).split() != subject.split():
        raise ValueError("Checkpoint subject exceeds its layout")
    return lines


def subject_art(lines):
    """Readable screen-size lettering on an opaque backing, without a shadow."""
    face = freetype.Face(SUBJECT_FONT)
    if any(not face.get_char_index(c) for line in lines for c in line):
        raise ValueError("Checkpoint font lacks a translated character")
    font = ImageFont.truetype(SUBJECT_FONT, SUBJECT_FONT_SIZE)
    image = Image.new("RGBA", (CELL_W, CELL_H))
    draw = ImageDraw.Draw(image)
    draw.rounded_rectangle(
        (2, 2, CELL_W - 3, CELL_H - 3),
        radius=4,
        fill=(79, 79, 79, 255),
        outline=(145, 145, 145, 255),
        width=1,
    )
    top = (CELL_H - len(lines) * SUBJECT_LINE_STEP) // 2
    for i, line in enumerate(lines):
        l, t, r, b = font.getbbox(line)
        w, h = r - l, b - t
        if w > CELL_W - 16 or h > SUBJECT_LINE_STEP - 1:
            raise ValueError("Checkpoint line exceeds its text area: " + line)
        draw.text(
            (
                (CELL_W - w) // 2 - l,
                top + i * SUBJECT_LINE_STEP + (SUBJECT_LINE_STEP - h) // 2 - t,
            ),
            line,
            font=font,
            fill="white",
        )
    rgba = np.asarray(image)
    if (
        rgba[0, :, 3].any()
        or rgba[-1, :, 3].any()
        or rgba[:, 0, 3].any()
        or rgba[:, -1, 3].any()
    ):
        raise ValueError("Checkpoint lettering reaches the sampling gutter")
    return rgba


def compile_subjects(pixels, palette, preview=None):
    if len(pixels) != 256 * 192 // 2 or len(palette) != 256:
        raise ValueError("Unsupported checkpoint atlas")
    result = np.zeros((SUBJECT_ATLAS_H, SUBJECT_ATLAS_W), np.uint8)
    report = []
    subjects = load_subjects()
    if len(subjects) != 23:
        raise ValueError("Checkpoint pointer cell conflicts with the subject catalog")
    for index, (school, subject) in enumerate(subjects):
        lines = subject_lines(school, subject)
        ink = subject_art(lines)
        left, top = index % 4 * CELL_W, index // 4 * CELL_H
        result[top : top + CELL_H, left : left + CELL_W] = quantize(ink, palette[:64])
        report.append(dict(school=school, subject=subject, lines=lines, uv=[left, top]))
    # The unused 24th atlas cell holds the callout pointer.
    pointer = Image.new("RGBA", (16, 16))
    draw = ImageDraw.Draw(pointer)
    draw.polygon(
        [(8, 1), (1, 13), (14, 13)],
        fill=(79, 79, 79, 255),
        outline=(145, 145, 145, 255),
        width=1,
    )
    result[210:226, 384:400] = quantize(np.asarray(pointer), palette[:64])
    if preview:
        import json

        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        colors = np.frombuffer(palette, np.uint8).reshape(-1, 4)
        Image.fromarray(colors[result], "RGBA").save(folder / "subjects.png")
        (folder / "subjects.json").write_text(
            json.dumps(report, indent=2), encoding="utf-8"
        )
    packed = (result[:, ::2] | result[:, 1::2] << 4).astype(np.uint8)
    return swizzle(packed.tobytes(), SUBJECT_ATLAS_W // 2, SUBJECT_ATLAS_H)


def compile_move_units(pixels, palettes, preview=None):
    if len(pixels) != 512 * 352 or len(palettes) != 2:
        raise ValueError("Unsupported movement HUD atlas")
    result = (
        np.frombuffer(unswizzle(pixels, 512, 352), np.uint8).reshape(352, 512).copy()
    )
    if result[320:340, 256:320].any():
        raise ValueError("Reserved singular-movement cell is occupied")
    a, b = [np.frombuffer(p, np.uint8).reshape(256, 4) for p in palettes]
    choices = np.flatnonzero(
        (a == b).all(axis=1) & (a[:, 0] == a[:, 1]) & (a[:, 1] == a[:, 2])
    )
    text = catalog()
    for key, x, y, width in [
        ("board_moves_many", 360, 0, 72),
        ("board_moves_one", 256, 320, 64),
    ]:
        ink = None
        for size in [11, 10, 9]:
            # These two CLUTs share transparent and opaque white entries.
            # Keep the lettering unoutlined on the counter's black backplate;
            # an opaque dark stroke would quantize into a white halo here.
            try:
                ink = outlined_text([text[key]], width, 20, size, 20, 0)
                break
            except ValueError:
                continue
        if ink is None:
            raise ValueError("Movement text exceeds its text area")
        result[y : y + 20, x : x + width] = quantize(ink, palettes[0], choices)
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(a[result], "RGBA").save(folder / "movement-hud.png")
    return swizzle(result.tobytes(), 512, 352)
