"""Measure board dialogue using the exact native byte-offset advance table."""

import re
from pathlib import Path

from tools.src.sc.text_layout import PAGE_PATTERN, StoryLayoutError


def load_board_layout(path="tools/src/eboot/board_dialogue_layout.inc"):
    text = Path(path).read_text(encoding="utf-8")
    result = {
        key: int(value, 0)
        for key, value in re.findall(
            r"^(BOARD_\w+) equ (0x[0-9A-Fa-f]+|\d+)$", text, re.MULTILINE
        )
    }
    if (
        result["BOARD_BODY_WIDTH"] != result["BOARD_BODY_TILES"] * 14
        or result["BOARD_BODY_ROWS"] != 2
    ):
        raise ValueError("Unsupported native board speech viewport")
    return result


def load_board_advances(path="tools/src/eboot/EBOOT.asm"):
    """Read the full table in native byte-offset units."""
    match = re.search(
        r"@vwfBoardGameTable:\s*;[^\n]*\n\s*\.db ([^\n]+)",
        Path(path).read_text(encoding="utf-8"),
    )
    if not match:
        raise ValueError("Missing native board advance table")
    table = bytes(map(int, match[1].split(",")))
    if len(table) < 0xD0:
        raise ValueError("Incomplete native board advance table")
    return table


def board_advance(character, glyphs, advances):
    glyph = glyphs[character]
    return 2 * (advances[glyph] if glyph <= 0xCF else 9)


def measure_board_line(text, glyphs, advances):
    # The rasterizer writes a 14px glyph at each byte offset. Including its
    # entire tile, rather than only advance, also bounds punctuation/overhang.
    pen = 0
    extent = 0
    for character in text:
        extent = max(extent, pen + 14)
        pen += board_advance(character, glyphs, advances)
    return extent


def reflow_board_script(text, glyphs, advances, width=196):
    changes = []
    issues = []

    def replace(m):
        old = m[3].rstrip("\n").split("\n")
        if all(measure_board_line(line, glyphs, advances) <= width for line in old):
            return m[0]
        lines = []
        current = ""
        for word in " ".join(old).split():
            if measure_board_line(word, glyphs, advances) > width:
                issues.append(
                    {
                        "page": m[2],
                        "error": "Full word exceeds native board viewport",
                        "text": word,
                    }
                )
                return m[0]
            candidate = (current + " " + word).strip()
            if current and measure_board_line(candidate, glyphs, advances) > width:
                lines.append(current)
                current = word
            else:
                current = candidate
        if current:
            lines.append(current)
        changes.append({"page": m[2], "before": old, "after": lines})
        return m[1] + "\n".join(lines) + "\n" + m[4]

    result = PAGE_PATTERN.sub(replace, text)
    if issues:
        raise StoryLayoutError(issues, changes)
    return result, changes
