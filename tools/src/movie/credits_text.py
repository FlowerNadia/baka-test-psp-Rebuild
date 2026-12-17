"""Measured ending credits from the Japanese/English UI workbook."""

import json
import os
from functools import lru_cache
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

from tools.src.text import catalog
from tools.src.union.latin_raster import LatinRasterFont

LATIN_FONT = os.path.join(
    os.environ.get("WINDIR", "C:/Windows"), "Fonts", "timesbd.ttf"
)
JAPANESE_FONT = os.path.join(
    os.environ.get("WINDIR", "C:/Windows"), "Fonts", "yumindb.ttf"
)


@lru_cache(maxsize=8)
def raster_font(path, size):
    return LatinRasterFont(path, size)


def font_for(text, size):
    latin = raster_font(LATIN_FONT, size)
    if all(latin.face.get_char_index(c) for c in text):
        return latin
    return raster_font(JAPANESE_FONT, size)


def wrap(text, size, width):
    if not isinstance(text, str) or not text.strip():
        raise ValueError("Credit translation is missing or empty")
    font = font_for(text, size)
    lines = []
    line = ""
    for word in text.split():
        trial = (line + " " + word).strip()
        l, t, r, b = font.getbbox(trial)
        if r - l > width:
            if not line:
                raise ValueError("Credit word requires a wider column: " + word)
            lines.append(line)
            line = word
            l, t, r, b = font.getbbox(word)
            if r - l > width:
                raise ValueError("Credit word requires a wider column: " + word)
        else:
            line = trial
    if line:
        lines.append(line)
    if " ".join(lines).split() != text.split():
        raise ValueError("Credit wrapping changed the wording")
    return lines


def line_ink(text, size, color):
    font = font_for(text, size)
    l, t, r, b = font.getbbox(text)
    # Baseline 15 is shared by every name/role line at these native sizes.
    height = 20
    baseline = 15 if size <= 14 else 17
    if baseline + t < 1 or baseline + b >= height - 1:
        raise ValueError("Credit glyph exceeds its common baseline cell: " + text)
    mask = Image.new("L", (r - l + 4, height))
    font.paint(mask, text, 2 - l, baseline)
    border = Image.new("RGBA", mask.size, (0, 0, 0, 0))
    border.putalpha(mask.filter(ImageFilter.MaxFilter(3)).point(lambda v: v * 3 // 4))
    face = Image.new("RGBA", mask.size, color)
    face.putalpha(mask)
    return Image.alpha_composite(border, face)


def layout_credits():
    spec = json.loads(Path("scripts/ending_credits.json").read_text(encoding="utf-8"))
    text = catalog()
    if spec["frames"] != 1530 or spec["fps"] != "30000/1001":
        raise ValueError("Ending timing changed")
    sections = []
    report = []
    events = spec["events"]
    cast = next(
        i for i, e in enumerate(events) if e.get("heading_key") == "ed_heading_cast"
    )
    staff = next(
        i for i, e in enumerate(events) if e.get("heading_key") == "ed_heading_staff"
    )
    for name, start, end, lo, hi in [
        ("original", 0, 140, 0, cast),
        ("cast", 150, 450, cast, staff),
        ("staff", 450, spec["roll_end_frame"], staff, len(events)),
    ]:
        placements = []
        y = 0
        for index, event in enumerate(events[lo:hi]):
            y += 0 if index == 0 else event["gap_before"]
            if event.get("heading_key"):
                key = event["heading_key"]
                ink = line_ink(text[key], spec["heading_size"], (247, 151, 166, 255))
                x = (480 - ink.width) // 2
                placements.append((x, y, ink))
                height = 24
                keys = [key]
            else:
                role = event.get("role_key")
                person = event["name_key"]
                keys = [k for k in [role, person] if k]
                role_lines = (
                    wrap(text[role], spec["role_size"], spec["role_right"] - 8)
                    if role
                    else []
                )
                name_lines = wrap(
                    text[person], spec["name_size"], spec["name_width"] - 4
                )
                height = max(len(role_lines), len(name_lines)) * spec["line_step"]
                for row, line in enumerate(role_lines):
                    ink = line_ink(line, spec["role_size"], (160, 184, 248, 255))
                    placements.append(
                        (
                            spec["role_right"] + 2 - ink.width,
                            y + row * spec["line_step"],
                            ink,
                        )
                    )
                for row, line in enumerate(name_lines):
                    ink = line_ink(line, spec["name_size"], (255, 255, 255, 255))
                    placements.append(
                        (spec["name_left"] - 2, y + row * spec["line_step"], ink)
                    )
            report.append(dict(section=name, keys=keys, y=y, height=height))
            y += height + 6
        canvas = Image.new("RGBA", (480, y))
        for x, py, ink in placements:
            if x < 2 or x + ink.width > 478 or py < 0 or py + ink.height > y:
                raise ValueError("Credits exceed the native canvas")
            canvas.alpha_composite(ink, (x, py))
        sections.append(dict(name=name, start=start, end=end, image=canvas))
    required = {
        k
        for e in events
        for k in [e.get("heading_key"), e.get("role_key"), e.get("name_key")]
        if k
    }
    emitted = {k for r in report for k in r["keys"]}
    if emitted != required:
        raise ValueError("A credited contributor or role was omitted")
    legal_text = text[spec["copyright_key"]]
    statements = ["©" + p.strip() for p in legal_text.split("©") if p.strip()]
    legal_lines = [line for statement in statements for line in wrap(statement, 8, 472)]
    if " ".join(legal_lines).split() != legal_text.split():
        raise ValueError("Ending copyright wording changed")
    if len(legal_lines) > 3:
        raise ValueError("Ending copyright exceeds the available height")
    legal = Image.new("RGBA", (480, 40))
    # Legal text is a distinct native-size footer, with its own shared baseline.
    for i, line in enumerate(legal_lines):
        f = font_for(line, 8)
        l, t, r, b = f.getbbox(line)
        mask = Image.new("L", (480, 12))
        f.paint(mask, line, (480 - (r - l)) // 2 - l, 9)
        edge = Image.new("RGBA", mask.size, (0, 0, 0, 0))
        edge.putalpha(mask.filter(ImageFilter.MaxFilter(3)))
        ink = Image.new("RGBA", mask.size, (255, 255, 255, 255))
        ink.putalpha(mask)
        legal.alpha_composite(Image.alpha_composite(edge, ink), (0, 4 + i * 10))
    return (
        sections,
        legal,
        dict(
            unique_credit_keys=len(required),
            ordered_events=len(events),
            entries=report,
            copyright_key=spec["copyright_key"],
            copyright_lines=legal_lines,
            no_wording_shortened=True,
            fonts=[LATIN_FONT, JAPANESE_FONT],
        ),
    )


def overlay_credits(number, original, sections, legal, legal_alpha):
    result = Image.fromarray(original).convert("RGBA")
    for section in sections:
        if section["start"] <= number <= section["end"]:
            canvas = section["image"]
            t = (number - section["start"]) / (section["end"] - section["start"])
            y = 272 - round(t * (272 + canvas.height))
            result.alpha_composite(canvas, (0, y))
    if legal_alpha > 0:
        footer = legal.copy()
        footer.putalpha(footer.getchannel("A").point(lambda v: round(v * legal_alpha)))
        result.alpha_composite(footer, (0, 232))
    return np.asarray(result.convert("RGB"))
