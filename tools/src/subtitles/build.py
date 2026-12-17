"""Compile the voice-cue workbook into subtitle data and a UI font."""

import json
import struct
import subprocess
from pathlib import Path

import freetype
import numpy as np
import pandas as pd
from PIL import Image

BOOK = Path("scripts/Baka__Test_Portable_Voice_Cues.xlsx")
FONT = "tools/src/eboot/FOT-RodinWanpaku Pro M.otf"
HEADERS = [
    "Clip ID",
    "Speaker",
    "Context",
    "Japanese",
    "English",
    "Status",
    "Group",
    "Character",
    "Duration (cs)",
    "Audio",
    "Source SHA256",
]


def font_atlas():
    face = freetype.Face(FONT)
    face.set_pixel_sizes(0, 12)
    atlas = np.zeros((128, 256), np.uint8)
    advances = []
    for code in range(32, 127):
        if not face.get_char_index(code):
            raise ValueError("Subtitle font lacks ASCII %d" % code)
        face.load_char(code)
        glyph = face.glyph
        bitmap = glyph.bitmap
        pixels = np.array(bitmap.buffer, np.uint8).reshape(
            bitmap.rows, abs(bitmap.pitch)
        )[:, : bitmap.width]
        if bitmap.pitch < 0:
            pixels = pixels[::-1]
        x = 2 + glyph.bitmap_left
        y = 12 - glyph.bitmap_top
        if x < 0 or y < 0 or x + bitmap.width > 16 or y + bitmap.rows > 16:
            raise ValueError("Subtitle glyph exceeds its 16x16-pixel cell: %s" % chr(code))
        u, v = ((code - 32) % 16) * 16, ((code - 32) // 16) * 16
        atlas[v + y : v + y + bitmap.rows, u + x : u + x + bitmap.width] = (
            pixels.astype(np.uint16) * 11 + 127
        ) // 255
        advances.append(glyph.advance.x >> 6)
    # 16x16 nine-slice cream card, white outer rim and blue inner rim.
    # The font uses white coverage entries 1..11; card colors 12..15 are separate.
    for y in range(16):
        for x in range(16):
            dx = max(5 - x, 0, x - 10)
            dy = max(5 - y, 0, y - 10)
            d = (dx * dx + dy * dy) ** 0.5
            if d <= 5:
                atlas[104 + y, x] = 15 if d > 4 else 14 if d > 3 else 13
    # One solid blue accent texel, isolated from rounded corners.
    atlas[104:108, 24:28] = 12
    palette = bytearray(64)
    for i in range(1, 12):
        palette[i * 4 : i * 4 + 4] = bytes([255, 255, 255, round(255 * i / 11)])
    for i, color in {
        12: (101, 190, 237, 255),
        13: (255, 253, 244, 234),
        14: (49, 131, 192, 255),
        15: (255, 255, 255, 255),
    }.items():
        palette[i * 4 : i * 4 + 4] = bytes(color)
    packed = (atlas[:, ::2] | (atlas[:, 1::2] << 4)).tobytes()
    return atlas, bytes(palette), packed, advances


def normalize(text):
    # Typography equivalents only; the original English stays in the workbook.
    return (
        str(text)
        .replace("\u2019", "'")
        .replace("\u2018", "'")
        .replace("\u201c", '"')
        .replace("\u201d", '"')
        .replace("\u2014", "--")
        .replace("\u2013", "-")
        .replace("\u2026", "...")
        .replace("\r\n", "\n")
    )


def paginate(text, advances, width, rows=2):
    text = normalize(text)
    if any(ord(c) < 32 and c != "\n" or ord(c) > 126 for c in text):
        raise ValueError("Unsupported subtitle glyph in %r" % text)

    def measure(line):
        return sum(advances[ord(c) - 32] for c in line)

    lines = []
    for paragraph in text.split("\n"):
        line = ""
        for word in paragraph.split():
            if measure(word) > width:
                raise ValueError("Unbroken subtitle word exceeds width: " + word)
            candidate = (line + " " + word).strip()
            if measure(candidate) > width:
                lines.append(line)
                line = word
            else:
                line = candidate
        lines.append(line)
    if not lines or not any(lines):
        raise ValueError("Empty approved subtitle")
    pages = ["\n".join(lines[i : i + rows]) for i in range(0, len(lines), rows)]
    if " ".join(" ".join(p.split()) for p in pages) != " ".join(text.split()):
        raise AssertionError("Subtitle pagination changed wording")
    return pages


def read_rows():
    frame = pd.read_excel(BOOK, sheet_name="Voice cues", keep_default_na=False)
    if list(frame.columns) != HEADERS:
        raise ValueError("Voice cue workbook columns changed")
    rows = frame.to_dict("records")
    if len(rows) != 967 or [int(row["Clip ID"]) for row in rows] != list(
        range(33, 1000)
    ):
        raise ValueError("Voice cue workbook must retain all 967 numeric clip IDs")
    return rows


def read_config():
    config = json.loads(
        Path("scripts/voice_subtitles.json").read_text(encoding="utf-8")
    )
    if (
        config["font_pixels"] != 12
        or config["body_lines_per_page"] != 2
        or config["line_step"] != 15
    ):
        raise ValueError(
            "Subtitle font/layout metrics require a matching native renderer"
        )
    if config["placement"] not in ["top", "bottom"]:
        raise ValueError("Invalid subtitle placement")
    if not (
        0 <= config["left"] < config["right"] <= 480
        and config["right"] - config["left"] >= 200
        and 0 <= config["top"] < config["bottom"] <= 272
    ):
        raise ValueError("Invalid subtitle safe area")
    if not (
        1 <= config["fade_frames"] <= 60
        and 1 <= config["minimum_reading_cs"] <= 1000
        and 1 <= config["reading_cs_per_character"] <= 20
        and 0 <= config["end_hold_cs"] <= 300
    ):
        raise ValueError("Invalid subtitle timing settings")
    return config


def build_catalog(rows, advances, config):
    records = []
    asm = []
    report = []
    pool = {}

    def pooled(text):
        if text not in pool:
            label = "subtitle_string_%d" % len(pool)
            pool[text] = label
            asm.extend(
                [
                    label + ":",
                    ".db " + ",".join(str(c) for c in text.encode("ascii") + b"\0"),
                ]
            )
        return pool[text]

    executable = Path("1_extracted/EBOOT.BIN").read_bytes()
    names = [
        row["translation"]
        for row in json.loads(
            Path("scripts/options_menu.json").read_text(encoding="utf-8")
        )["characters"]
    ]
    for row in rows:
        clip = int(row["Clip ID"])
        group = int(row["Group"])
        actor = int(row["Character"])
        if not 0 <= group < 107:
            raise ValueError("Invalid subtitle cue group")
        base = struct.unpack_from(
            "<I", executable, 0x08930D38 - 0x08804000 + 0xC0 + group * 4
        )[0]
        count = struct.unpack_from(
            "<I", executable, 0x08930EE4 - 0x08804000 + 0xC0 + group * 4
        )[0]
        if (
            not 0 <= actor < count
            or base + actor != clip
            or row["Speaker"] != names[actor]
        ):
            raise ValueError("Cue ID/group/speaker mismatch: %d" % clip)
        original = Path("1_extracted/union/%05d.bin" % clip).read_bytes()
        from tools.src.subtitles.catalog import sha256

        if sha256(original) != row["Source SHA256"]:
            raise ValueError("Cue audio provenance mismatch: %d" % clip)
        rate, samples = struct.unpack_from(">II", original, 8)
        duration = (samples * 100 + rate - 1) // rate
        if int(row["Duration (cs)"]) != duration:
            raise ValueError("Cue duration differs from original audio")
        if row["Status"] not in [
            "approved",
            "needs audio review",
            "transcript draft",
            "untranscribed",
            "nonverbal",
        ]:
            raise ValueError("Unknown voice-cue review status: %r" % row["Status"])
        if row["Status"] != "approved":
            records.append(".word 0")
            continue
        if not row["Japanese"].strip() or not row["English"].strip():
            raise ValueError("Approved cue lacks Japanese/English: %d" % clip)
        pages = paginate(
            row["English"], advances, config["right"] - config["left"] - 20
        )
        speaker = normalize(row["Speaker"])
        if (
            len(paginate(speaker, advances, config["right"] - config["left"] - 20)) != 1
            or "\n"
            in paginate(speaker, advances, config["right"] - config["left"] - 20)[0]
        ):
            raise ValueError("Full subtitle speaker name needs more width")
        label = "subtitle_cue_%d" % clip
        speaker_label = pooled(speaker)
        text_label = pooled("\f".join(pages))
        asm.extend(
            [
                ".align 4",
                label + ":",
                ".word " + speaker_label,
                ".word " + text_label,
                ".dh %d,%d" % (duration, len(normalize(row["English"]))),
                ".dh %d,0" % len(pages),
            ]
        )
        records.append(".word " + label)
        report.append(
            dict(
                clip=clip,
                speaker=speaker,
                japanese=row["Japanese"],
                english=row["English"],
                pages=pages,
                duration_cs=duration,
            )
        )
    return records, asm, report


def write_subtitle_data(output, config, advances, records, asm):
    header = """/* Generated from the voice-cue workbook. */
#define SUB_LEFT %d
#define SUB_RIGHT %d
#define SUB_TOP %d
#define SUB_BOTTOM %d
#define SUB_BOTTOM_PLACEMENT %d
#define SUB_MIN_READ_CS %d
#define SUB_READ_CS_PER_CHAR %d
#define SUB_END_HOLD_CS %d
#define SUB_FADE_FRAMES %d
""" % (
        config["left"],
        config["right"],
        config["top"],
        config["bottom"],
        config["placement"] == "bottom",
        config["minimum_reading_cs"],
        config["reading_cs_per_character"],
        config["end_hold_cs"],
        config["fade_frames"],
    )
    (output / "config.h").write_text(header)
    data = [
        ".align 16",
        "subtitle_font_pixels:",
        '.incbin "font.bin"',
        ".align 16",
        "subtitle_palette:",
        '.incbin "palette.bin"',
        ".align 4",
        "subtitle_texture:",
        ".word subtitle_font_pixels",
        ".dh 256,128,4,0",
        ".word 0",
        ".dh 256,0",
        ".word subtitle_palette",
        ".dh 2,0",
        ".word 0,0",
        "subtitle_advances:",
        ".db " + ",".join(map(str, advances)),
        ".align 4",
        "subtitle_records:",
        *records,
        *asm,
    ]
    (output / "data.inc").write_text("\n".join(data) + "\n")


def generate_subtitles():
    config = read_config()
    atlas, palette, packed, advances = font_atlas()
    output = Path("tools/src/subtitles/generated")
    output.mkdir(parents=True, exist_ok=True)
    (output / "font.bin").write_bytes(packed)
    (output / "palette.bin").write_bytes(palette)
    rows = read_rows()
    records, asm, report = build_catalog(rows, advances, config)
    write_subtitle_data(output, config, advances, records, asm)
    preview = Path("3_patched/previews/voice-subtitles")
    preview.mkdir(parents=True, exist_ok=True)
    rgba = np.frombuffer(palette, np.uint8).reshape(16, 4)[atlas]
    Image.fromarray(rgba, "RGBA").save(preview / "font-and-frame.png")
    (preview / "catalog.json").write_text(
        json.dumps(
            dict(total=len(rows), approved=len(report), cues=report),
            ensure_ascii=False,
            indent=2,
        )
        + "\n",
        encoding="utf-8",
    )
    compiler = "psp-gcc"
    # Keep the runtime's integer divisions out of branch delay slots.
    subprocess.run(
        [
            compiler,
            "-O2",
            "-fno-delayed-branch",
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
            "tools/src/subtitles/runtime.c",
            "-o",
            "tools/src/subtitles/generated/runtime.o",
        ],
        check=True,
    )
    print(
        "Subtitles: %d of %d clips approved"
        % (len(report), len(rows))
    )
    return report


if __name__ == "__main__":
    generate_subtitles()
