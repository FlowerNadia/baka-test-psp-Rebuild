"""Captions and frame layouts for native image-based dialogs."""

import hashlib
import json
import struct
import subprocess
from pathlib import Path

import freetype
import numpy as np
import pandas as pd
from PIL import Image

from tools.src.pr.resident_ui import FONT
from tools.src.union.battle_names import load_battle_names
from tools.src.union.indexed_texture import swizzle

COUNT = 50
BASE = 0x08804000 - 0xC0


def read_captions():
    config = json.loads(Path("scripts/native_dialogs.json").read_text(encoding="utf-8"))
    records = config["recipes"]
    if [row["id"] for row in records] != list(range(COUNT)):
        raise ValueError("All 50 native dialog recipes require explicit coverage")
    original = Path("1_extracted/EBOOT.BIN").read_bytes()
    raw = original[0x08947AE0 - BASE : 0x08947AE0 - BASE + COUNT * 40]
    if hashlib.sha256(raw).hexdigest() != config["recipe_sha256"]:
        raise ValueError(
            "Native dialog recipes changed; source extraction/review required"
        )
    frame = pd.read_excel(
        "scripts/Baka__Test_Portable_Eboot_text.xlsx",
        sheet_name="UI additions",
        keep_default_na=False,
    )
    keys = {}
    japanese = {}
    for row in frame.itertuples(index=False, name=None):
        if row[0] in keys:
            raise ValueError("Duplicate UI translation key: " + str(row[0]))
        keys[row[0]] = row[2]
        japanese[row[0]] = row[1]

    def text(key):
        value = keys.get(key)
        if not isinstance(value, str) or not value.strip():
            raise ValueError("Missing or empty native-dialog translation: " + key)
        if not isinstance(japanese.get(key), str) or not japanese[key].strip():
            raise ValueError("Missing Japanese dialog source: " + key)
        return " ".join(value.split())

    text(
        "ui_storage_check"
    )  # Require both workbook columns for shared callback text too.
    warning = keys["ui_storage_check"].splitlines()
    if len(warning) != 3:
        raise ValueError("Storage source must contain three lines")
    names = load_battle_names()
    captions = []
    for row in records:
        if (
            not isinstance(row.get("original_japanese"), str)
            or not row["original_japanese"].strip()
        ):
            raise ValueError("Native recipe Japanese source is missing or empty")
        native = struct.unpack_from("<20H", raw, row["id"] * 40)
        if (
            row["effect"] != native[11]
            or row["original_frame"] != list(native[2:6])
            or row["original_fragments"] != [n for n in native[12:] if n < 83]
        ):
            raise ValueError("Native dialog source metadata mismatch: %d" % row["id"])
        if row["answers"] != (row["effect"] in [1, 4, 5, 6, 7, 9, 11, 12]):
            raise ValueError("Dialog answer behavior mismatch")
        parts = []
        for key in row["keys"]:
            if key == "@storage_warning":
                parts.append(" ".join(warning[1:]))
            elif key == "ui_storage_check":
                parts.extend([warning[0], " ".join(warning[1:])])
            else:
                parts.append(text(key))
        value = "\n".join(parts)
        if "character" in row:
            value = value.replace("{character}", names[row["character"]])
        if "{" in value or "}" in value:
            raise ValueError("Unresolved dialog template value")
        captions.append(dict(row, text=value))
    if captions[7]["text"].splitlines()[0] != text("ui_storage_saving") or captions[11][
        "text"
    ].splitlines()[0] != text("ui_storage_loading"):
        raise ValueError(
            "Native saving/loading recipe mapping must match original source"
        )
    return captions


def font_plan(texts):
    face = freetype.Face(FONT)
    face.set_pixel_sizes(0, 13)
    chars = sorted(set("".join(texts)) - {"\n"})
    if len(chars) >= 254:
        raise ValueError("Dialog character catalog exceeds encoded glyph range")
    items = {}
    for char in chars:
        if not face.get_char_index(char):
            raise ValueError("Modal font lacks " + repr(char))
        face.load_char(char)
        g = face.glyph
        b = g.bitmap
        coverage = np.array(b.buffer, np.uint8).reshape(b.rows, abs(b.pitch))[
            :, : b.width
        ]
        if b.pitch < 0:
            coverage = coverage[::-1]
        advance = g.advance.x >> 6
        if not coverage.size:
            items[char] = dict(u=0, v=0, w=0, advance=advance, xoff=0, pixels=None)
            continue
        left = min(0, g.bitmap_left)
        right = max(advance, g.bitmap_left + b.width)
        width = right - left + 2
        cell = np.zeros((16, width), np.uint8)
        x = 1 + g.bitmap_left - left
        y = 12 - g.bitmap_top
        if y < 1 or y + b.rows > 15 or width > 128:
            raise ValueError("Modal glyph exceeds gutters: " + repr(char))
        cell[y : y + b.rows, x : x + b.width] = (
            coverage.astype(np.uint16) * 15 + 127
        ) // 255
        items[char] = dict(w=width, advance=advance, xoff=left - 1, pixels=cell)
    used = [0] * 8
    atlas = np.zeros((128, 128), np.uint8)
    for char in sorted(chars, key=lambda c: (-items[c]["w"], c)):
        item = items[char]
        if not item["w"]:
            continue
        row = next((r for r, n in enumerate(used) if n + item["w"] <= 128), None)
        if row is None:
            raise ValueError(
                "Modal glyphs exceed the font atlas"
            )
        u, v = used[row], row * 16
        used[row] += item["w"]
        item.update(u=u, v=v)
        atlas[v : v + 16, u : u + item["w"]] = item["pixels"]
    return chars, items, atlas


def wrap(text, items, width):
    lines = []

    def measure(value):
        return sum(items[c]["advance"] for c in value)

    for paragraph in text.split("\n"):
        line = ""
        for word in paragraph.split():
            if measure(word) > width:
                raise ValueError("Modal word exceeds the frame width: " + word)
            candidate = (line + " " + word).strip()
            if line and measure(candidate) > width:
                lines.append(line)
                line = word
            else:
                line = candidate
        if line:
            lines.append(line)
    if " ".join(lines).split() != text.split():
        raise ValueError("Modal wrapping changed the translation")
    return lines


def generate_modal_ui():
    captions = read_captions()
    chars, items, atlas = font_plan([row["text"] for row in captions])
    codes = {c: i + 1 for i, c in enumerate(chars)}
    output = Path("tools/src/pr/generated")
    output.mkdir(parents=True, exist_ok=True)
    packed = (atlas[:, ::2] | atlas[:, 1::2] << 4).astype(np.uint8).tobytes()
    (output / "modal_font.bin").write_bytes(swizzle(packed, 64, 128))
    lines = [
        ".align 16",
        "modal_font_pixels:",
        '.incbin "modal_font.bin"',
        ".align 4",
        "modal_glyphs:",
    ]
    for char in chars:
        g = items[char]
        lines.append(
            ".db "
            + ",".join(
                map(str, [g["u"], g["v"], g["w"], g["advance"], g["xoff"] & 255, 0])
            )
        )
    lines.extend([".align 4", "modal_captions:"])
    records = []
    patches = [
        "; Generated by tools/src/pr/modal_ui.py"
    ]
    report = []
    for row in captions:
        x, y, w, h = row["original_frame"]
        body = wrap(row["text"], items, w - 28)
        height = max(h, 16 * len(body) + (46 if row["answers"] else 24))
        height = (height + 1) & ~1
        if height > 264:
            raise ValueError(
                "Dialog height exceeds 264 pixels: %d" % row["id"]
            )
        top = 136 - height // 2
        answer = top + height - 30
        screen_y = top + 12
        if row["answers"] and screen_y + 16 * (len(body) - 1) + 15 > answer - 3:
            raise ValueError("Modal body crosses answer margin")
        for line in body:
            width = sum(items[c]["advance"] for c in line)
            cursor = 240 - width // 2
            for char in line:
                g = items[char]
                if g["w"] and (
                    cursor + g["xoff"] + 1 < x + 12
                    or cursor + g["xoff"] + g["w"] - 1 > x + w - 12
                ):
                    raise ValueError("Modal glyph crosses its side margin: " + line)
                cursor += g["advance"]
        label = "modal_text_%d" % row["id"]
        data = []
        for i, line in enumerate(body):
            if i:
                data.append(255)
            data.extend(codes[c] for c in line)
        data.append(0)
        records.extend([label + ":", ".db " + ",".join(map(str, data))])
        lines.extend(
            [
                ".word " + label,
                ".dh %d,%d" % (screen_y, answer),
                ".db %d,0,0,0" % row["answers"],
            ]
        )
        patches.extend(
            [
                ".org 0x%08X" % (0x08947AE0 + row["id"] * 40 + 6),
                ".dh %d,%d,%d" % (top, w, height),
                ".endorg",
            ]
        )
        report.append(
            dict(
                row,
                lines=body,
                frame=[x, top, w, height],
                caption_y=screen_y,
                answer_y=answer,
                font_pixels=13,
            )
        )
    (output / "modal_data.inc").write_text(
        "\n".join(lines + records) + "\n", encoding="utf-8"
    )
    Path("tools/src/eboot/modal_dialog_layout.inc").write_text(
        "\n".join(patches) + "\n", encoding="utf-8"
    )
    subprocess.run(
        [
            "psp-gcc",
            "-Os",
            "-G0",
            "-march=mips2",
            "-fno-pic",
            "-mno-abicalls",
            "-fno-builtin",
            "-fno-common",
            "-std=c99",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-c",
            "tools/src/pr/modal_runtime.c",
            "-o",
            str(output / "modal_runtime.o"),
        ],
        check=True,
    )
    folder = Path("3_patched/previews/native-dialogs")
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "coverage.json").write_text(
        json.dumps(
            dict(
                total=COUNT,
                translated=COUNT,
                unknown=0,
                glyphs=len(chars),
                font_bytes=8192,
                dialogs=report,
            ),
            ensure_ascii=False,
            indent=2,
        )
        + "\n",
        encoding="utf-8",
    )
    Image.fromarray(atlas * 17).save(folder / "font.png")
    print(
        f"Native dialogs: generated {len(report)} captions and {len(chars)} glyphs."
    )
    return report
