"""Measure native EBOOT panels with their runtime font metrics."""

import json
from functools import lru_cache
from pathlib import Path

from tools.src.eboot.card_text import font14_advances, load_board_glyphs
from tools.src.lt.story_font import compile_story_latin
from tools.src.sc.text_layout import ASCII_GLYPHS

PANEL_WIDTH = 130
PANEL_FIRST_TITLE = 70
PANEL_FIRST_BODY = 199
PANEL_COUNT = 10
FONT14_OFFSET = 0x32000
FONT14_RECORD = 56
EQUIPMENT_NAME_X = 58
EQUIPMENT_BASE_WIDTH = 130


def load_panel_glyphs():
    glyphs = load_board_glyphs()
    # The EBOOT inserter maps an ASCII comma through its ideographic comma
    # alias. Story scripts use another glyph; keep this panel's measurement
    # identical to the bytes actually emitted by generateASMTranslation.
    glyphs[","] = glyphs["、"]
    return glyphs


@lru_cache(maxsize=4096)
def glyph_bounds(font, glyph):
    record = font[glyph * FONT14_RECORD : (glyph + 1) * FONT14_RECORD]
    if len(record) != FONT14_RECORD:
        raise ValueError("Missing native panel glyph")
    columns = [
        x
        for y in range(14)
        for x in range(16)
        if (record[y * 4 + x // 4] >> (x % 4 * 2)) & 3
    ]
    # patch_pr left-aligns the first 0x120 native glyphs before they are used
    # by the VWF rasterizer. Measure that same final font, not its centered
    # source cells. The native renderer reads fourteen pixels per tile.
    shift = min(columns) if columns and glyph < 0x120 else 0
    columns = [x - shift for x in columns if 0 <= x - shift < 14]
    return (min(columns), max(columns) + 1) if columns else None


def text_bounds(text, glyphs, advances, font):
    pen = 0
    left = None
    right = 0
    for c in text:
        glyph = glyphs[c]
        bounds = glyph_bounds(font, glyph)
        if bounds:
            left = min(left, pen + bounds[0]) if left is not None else pen + bounds[0]
            right = max(right, pen + bounds[1])
        pen += advances[glyph] if glyph <= 0xCF else 18
    return (left or 0, right)


def prepare_board_panel_text(entries):
    glyphs = load_panel_glyphs()
    advances = font14_advances()
    font = Path("0_original/DATA/pr.bin").read_bytes()[FONT14_OFFSET:]
    wrapped = {}
    metrics = []
    report = []
    for kind in range(PANEL_COUNT):
        title = " ".join(entries[PANEL_FIRST_TITLE + kind])
        left, right = text_bounds(title, glyphs, advances, font)
        if right - left > PANEL_WIDTH:
            raise ValueError("Board-panel heading exceeds 130px: " + title)
        title_x = (PANEL_WIDTH - (right - left)) // 2 - left
        words = " ".join(entries[PANEL_FIRST_BODY + kind]).split()
        lines = []
        line = ""
        for word in words:
            if text_bounds(word, glyphs, advances, font)[1] > PANEL_WIDTH:
                raise ValueError("Board-panel word exceeds 130px: " + word)
            candidate = (line + " " + word).strip()
            if line and text_bounds(candidate, glyphs, advances, font)[1] > PANEL_WIDTH:
                lines.append(line)
                line = word
            else:
                line = candidate
        if line:
            lines.append(line)
        if not lines or len(lines) > 5:
            raise ValueError("Board-panel description exceeds five rows")
        if " ".join(lines).split() != words:
            raise ValueError("Board-panel wording changed")
        delta = 14 * max(0, len(lines) - 2)
        wrapped[PANEL_FIRST_BODY + kind] = lines
        metrics.append("    .dh %d,%d" % (title_x, delta))
        report.append(
            dict(
                kind=kind,
                title=title,
                title_x=title_x,
                lines=lines,
                height_delta=delta,
                widths=[text_bounds(s, glyphs, advances, font)[1] for s in lines],
            )
        )
    data = "global_board_panel_metrics:\n" + "\n".join(metrics) + "\n"
    return wrapped, data, report


def generate_board_choice_layout(entries):
    text = " ".join(entries[127])
    if not text.strip():
        raise ValueError("Equipment-space question is missing")
    font = Path("0_original/DATA/pr.bin").read_bytes()[0x32000:]
    left, right = text_bounds(text, load_panel_glyphs(), font14_advances(), font)
    padding = 7
    frame_right = 297
    cap_width = 8
    outer_width = (right - left + 2 * padding + 1) // 2 * 2
    width = outer_width - 2 * cap_width
    frame_x = frame_right - outer_width
    text_x = frame_x + padding - left
    if frame_x < 4:
        raise ValueError("Equipment-space question extends past the left screen margin")
    assembly = (
        "; Measured full-size native question; keep its right edge and the choices fixed.\n"
        ".org 0x08846FAC\n    li a3,%d\n.endorg\n"
        ".org 0x08847B88\n    li a1,%d\n.endorg\n"
        ".org 0x08847B90\n    li a3,%d\n.endorg\n"
    ) % (text_x, frame_x, width)
    Path("tools/src/eboot/board_choice_layout.inc").write_text(
        assembly, encoding="utf-8"
    )
    report = dict(
        text=text,
        font="original board font 9, full 14px glyphs",
        ink_bounds=[left, right],
        frame=[frame_x, 184, outer_width, 34],
        frame_middle_width=width,
        text_origin=[text_x, 194],
        padding=padding,
        frame_right=frame_right,
        choices_origin=[297, 184],
        choices_count=3,
    )
    Path("4_build").mkdir(exist_ok=True)
    Path("4_build/board-choice-layout.json").write_text(
        json.dumps(report, indent=2) + "\n"
    )
    return report


def generate_equipment_popup_layout(entries):
    glyphs = load_panel_glyphs()
    advances = font14_advances()
    font = Path("0_original/DATA/pr.bin").read_bytes()[0x32000:]

    def text(index):
        value = " ".join(entries[index])
        if not value:
            raise ValueError("Equipment popup source is empty: %d" % index)
        return value

    def bounds(value):
        return text_bounds(value, glyphs, advances, font)

    title = text(155)
    area = text(154)
    owner = text(156)
    unowned = text(157)
    if (
        bounds(area)[1] > EQUIPMENT_NAME_X - 8
        or bounds(owner)[1] > EQUIPMENT_NAME_X - 8
    ):
        raise ValueError("Equipment popup labels need a wider value-column offset")
    names = [text(index) for index in range(97, 106)]
    classes = [text(index) for index in range(90, 97)]
    rights = [
        bounds(title)[1],
        *[EQUIPMENT_NAME_X + bounds(value)[1] for value in names + classes + [unowned]],
    ]
    width = (max(EQUIPMENT_BASE_WIDTH, *rights) + 1) & ~1
    if width > 372:
        raise ValueError("Equipment popup exceeds 372px")
    left, right = bounds(title)
    title_x = (width - (right - left)) // 2 - left
    Path("tools/src/eboot/equipment_popup_layout.inc").write_text(
        "; Generated from the existing EBOOT workbook and final native font14 metrics.\n"
        ".definelabel EQUIPMENT_CONTENT_WIDTH,%d\n"
        ".org 0x08842358 :: li a3,%d\n.endorg\n" % (width, title_x),
        encoding="utf-8",
    )
    report = dict(
        content_width=width,
        frame_width=width + 16,
        title=title,
        title_x=title_x,
        name_x=EQUIPMENT_NAME_X,
        side_padding=8,
        viewport_right=392,
        unowned=unowned,
        owners=[
            dict(
                name=value,
                ink=list(bounds(value)),
                row_right=EQUIPMENT_NAME_X + bounds(value)[1],
            )
            for value in names
        ],
        classes=[
            dict(name=value, row_right=EQUIPMENT_NAME_X + bounds(value)[1])
            for value in classes
        ],
    )
    folder = Path("3_patched/previews/equipment-popup")
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "layout.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
    return report


def generate_setup_heading_layout(
    entries, path="tools/src/eboot/setup_parameter_layout.inc"
):
    if len(entries[59]) != 1:
        raise ValueError("Parameter heading must be one line")
    text = entries[59][0]
    if not text.strip() or any(c not in ASCII_GLYPHS for c in text):
        raise ValueError("Parameter heading is empty or contains an unsupported glyph")
    font = compile_story_latin(Path("0_original/DATA/lt.bin").read_bytes())
    pen = 0
    occupied = []
    for c in text:
        record = font[ASCII_GLYPHS[c] * 92 : (ASCII_GLYPHS[c] + 1) * 92]
        occupied.extend(
            pen + x
            for y in range(18)
            for x in range(18)
            if (record[y * 5 + x // 4] >> ((x % 4) * 2)) & 3
        )
        pen += record[91] * 2
    left, right = min(occupied), max(occupied) + 1
    # Native 24px corners surround a 224px middle. Keep the original center
    # and at least 26px from each outer edge so letters clear the dark rim.
    width = right - left
    frame_width = max(272, (width + 52 + 1) // 2 * 2)
    if right > 360 or frame_width > 448:
        raise ValueError("Parameter heading exceeds the viewport: " + text)
    frame_left = (480 - frame_width) // 2
    draw_left = 240 - (width + 1) // 2
    origin = draw_left - left + 1  # setup_draw_help_rows draws at argument X-1.
    Path(path).write_text(
        "; Generated from EBOOT entry 59 and the active LT metrics.\n"
        f"SETUP_PARAMETER_HEADING_X equ {origin}\n"
        f"SETUP_PARAMETER_FRAME_X equ {frame_left}\n"
        f"SETUP_PARAMETER_FRAME_MIDDLE equ {frame_width-48}\n",
        encoding="utf-8",
    )
    report = dict(
        text=text,
        source_entry=59,
        ink_bounds=[left, right],
        ink_width=width,
        native_x_argument=origin,
        screen_ink=[draw_left, draw_left + width],
        frame_bounds=[frame_left, frame_left + frame_width],
        frame_middle_width=frame_width - 48,
        font_size=18,
        visible_rows=1,
    )
    output = Path("3_patched/previews/setup-parameters")
    output.mkdir(parents=True, exist_ok=True)
    (output / "heading-layout.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
