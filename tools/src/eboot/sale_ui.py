"""Sell-menu columns and header labels."""

import json
import math
import struct
import subprocess
from pathlib import Path

import numpy as np
import pandas as pd
from PIL import Image, ImageDraw, ImageFont

from tools.src.eboot.card_text import font14_advances
from tools.src.eboot.panel_layout import load_panel_glyphs, text_bounds
from tools.src.pr.resident_ui import FONT
from tools.src.union.indexed_texture import read_original_pixels, swizzle, unswizzle


def label_plan():
    spec = json.loads(Path("scripts/sale_menu.json").read_text(encoding="utf-8"))
    if [r["id"] for r in spec["headers"]] != [86, 84, 85, 130, 131]:
        raise ValueError("All five Japanese sell-menu labels require coverage")
    rows = pd.read_excel(
        "scripts/Baka__Test_Portable_Eboot_text.xlsx",
        sheet_name="UI additions",
        keep_default_na=False,
    )
    values = {}
    for row in rows.itertuples(index=False, name=None):
        if row[0] in values:
            raise ValueError("Duplicate UI source: " + str(row[0]))
        values[row[0]] = (row[1], row[2])
    font = ImageFont.truetype(FONT, 10)
    result = []
    for row in spec["headers"]:
        jp, text = values.get(row["key"], ("", ""))
        if (
            jp != row["japanese"]
            or not isinstance(text, str)
            or not text.strip()
            or "\n" in text
        ):
            raise ValueError("Missing Japanese/English sell label: " + row["key"])
        box = font.getbbox(text, anchor="ls")
        width = math.ceil(max(font.getlength(text), box[2])) + 4
        if width > row["right"] - row["left"] - 4:
            raise ValueError("Sell label exceeds its column: " + text)
        mask = Image.new("1", (width, 16))
        ImageDraw.Draw(mask).text((2, 10), text, font=font, fill=1, anchor="ls")
        mask = np.asarray(mask, np.uint8) * 255
        if (
            not mask.any()
            or mask[0].any()
            or mask[13:].any()
            or mask[:, 0].any()
            or mask[:, -1].any()
        ):
            raise ValueError(
                "Sell label crosses its native header/glyph gutter: " + text
            )
        result.append(
            dict(
                row,
                text=text,
                width=width,
                x=row["left"] + (row["right"] - row["left"] - width) // 2,
                mask=mask,
            )
        )
    used = [0, 0]
    atlas = np.zeros((32, 128), np.uint8)
    for row in sorted(result, key=lambda r: -r["width"]):
        y = next((n for n in range(2) if used[n] + row["width"] <= 128), None)
        if y is None:
            raise ValueError(
                "Sell labels exceed the available atlas cells"
            )
        row.update(u=used[y], v=y * 16)
        atlas[y * 16 : y * 16 + 16, used[y] : used[y] + row["width"]] = row["mask"]
        used[y] += row["width"]
    return spec, result, atlas


def generate_sale_ui(entries):
    spec, rows, atlas = label_plan()
    base = 0x08804000 - 0xC0
    original = Path("1_extracted/EBOOT.BIN").read_bytes()
    if (
        list(original[0x0893C930 - base : 0x0893C934 - base])
        != spec["original_gp_caps"]
        or sum(spec["original_gp_caps"]) != 10
    ):
        raise ValueError("Sell GP cap changed; row capacity needs review")
    glyphs = load_panel_glyphs()
    advances = font14_advances()
    font = Path("0_original/DATA/pr.bin").read_bytes()[0x32000:]
    items = []
    for index in range(80, 97):
        text = " ".join(entries[index])
        left, right = text_bounds(text, glyphs, advances, font)
        x = spec["item_x"] if index < 90 else 34
        end = spec["dividers"][1] if index < 90 else spec["dividers"][0]
        if (
            not text
            or x + left < (spec["dividers"][0] + 6 if index < 90 else 30)
            or x + right > end - 6
        ):
            raise ValueError("Full sell row needs a wider column: " + text)
        items.append(
            dict(entry=index, text=text, x=x, ink=[left, right], column_right=end)
        )
    # The shared atlas and both native palettes stay byte-for-byte intact.
    archive = Path("1_extracted/union/01160.bin").read_bytes()
    meta = json.loads(Path("tools/src/union/cgs.json").read_text())["1160"]
    for p in meta["content"]["pallete"][3:5]:
        colors = archive[p["offset"] : p["offset"] + p["size"]]
        if colors[:4] != bytes(4) or colors[-4:] != bytes([255] * 4):
            raise ValueError("Sell font requires shared neutral indices 0 and 255")
    out = Path("tools/src/pr/generated")
    out.mkdir(parents=True, exist_ok=True)
    (out / "sale_labels.bin").write_bytes(swizzle(atlas.tobytes(), 128, 32))
    data = [
        ".align 16",
        "sale_header_pixels:",
        '.incbin "sale_labels.bin"',
        ".align 4",
        "sale_header_labels:",
    ]
    for r in rows:
        data.append(
            ".dh %d,%d,%d,%d,%d,0" % (r["id"], r["u"], r["v"], r["width"], r["x"])
        )
    (out / "sale_data.inc").write_text("\n".join(data) + "\n", encoding="utf-8")
    patches = {
        0x08844590: "addiu a1,s4,%d" % spec["row_text_y"],
        0x088445C8: "ori a3,zero,%d" % spec["item_x"],
        0x08845724: "ori a1,zero,260",
        0x08845760: "addiu a1,s4,2",
        0x088457C0: "ori a1,zero,83",
    }
    for a, x in zip([0x088459DC, 0x088459F4, 0x08845A0C], spec["dividers"]):
        patches[a] = "ori a1,zero,%d" % x
    for a in [
        0x08845704,
        0x0884571C,
        0x0884574C,
        0x088459EC,
        0x08845A04,
        0x08845A1C,
        0x08845C14,
        0x08845C2C,
    ]:
        patches[a] = "jal draw_sale_label-0x08804000"
    for a in [0x0884585C, 0x08845890]:
        patches[a] = "jal draw_sale_row_strip-0x08804000"
    patches[0x08845924] = "jal draw_sale_star-0x08804000"
    Path("tools/src/eboot/sale_layout.inc").write_text(
        "; Generated by tools/src/eboot/sale_ui.py\n"
        + "\n".join(
            ".org 0x%08X :: %s\n.endorg" % (a, code)
            for a, code in sorted(patches.items())
        )
        + "\n",
        encoding="utf-8",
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
            "tools/src/eboot/sale_ui.c",
            "-o",
            str(out / "sale_ui.o"),
        ],
        check=True,
    )
    folder = Path("3_patched/previews/sale-menu")
    folder.mkdir(parents=True, exist_ok=True)
    Image.fromarray(atlas).save(folder / "labels.png")
    report = dict(
        headers=[{k: v for k, v in r.items() if k != "mask"} for r in rows],
        items=items,
        dividers=spec["dividers"],
        gp_column=[244, 294],
        gp_maximum=10,
        stars_per_row=5,
        row_height=20,
        row_step=22,
        header_font_pixels=10,
        private_font_bytes=4096,
        patches=[hex(a) for a in sorted(patches)],
    )
    (folder / "layout.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    extracted = Path("1_extracted/ui/sale-menu")
    extracted.mkdir(parents=True, exist_ok=True)
    p = meta["content"]["pixel"][3]
    palette = meta["content"]["pallete"][3]
    colors = np.frombuffer(
        archive[palette["offset"] : palette["offset"] + palette["size"]], np.uint8
    ).reshape(256, 4)
    pixels = np.frombuffer(
        unswizzle(read_original_pixels(archive, p), 512, 352), np.uint8
    ).reshape(352, 512)
    for r in rows:
        u, v = struct.unpack_from("<2H", original, 0x089396A8 - base + r["id"] * 4)
        w, h = struct.unpack_from("<2H", original, 0x08938A00 - base + r["id"] * 8)
        Image.fromarray(colors[pixels[v : v + h, u : u + w]]).save(
            extracted / ("%d.png" % r["id"])
        )
    (extracted / "text-and-layout.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(
        "Generated sell-menu layout"
    )
