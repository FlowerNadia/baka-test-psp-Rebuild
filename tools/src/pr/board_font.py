"""Align native 14px Latin descenders with the other lowercase letters."""

from pathlib import Path

from tools.src.sc.text_layout import load_glyphs

FONT_OFFSET = 0x32000
FONT_COUNT = 0x120
ROW_BYTES = 4
GLYPH_BYTES = 14 * ROW_BYTES
DESCENDERS = "gjpqy"


def align_descenders(font, glyphs):
    if len(font) != FONT_COUNT * GLYPH_BYTES:
        raise ValueError("Unsupported native board font layout")
    result = bytearray(font)
    for character in DESCENDERS:
        offset = glyphs[character] * GLYPH_BYTES
        record = font[offset : offset + GLYPH_BYTES]
        # The source letters have one spare bottom row. Moving the complete
        # bitmap aligns their bowl/dot with o/i without losing the descender.
        if len(record) != GLYPH_BYTES or record[-ROW_BYTES:] != bytes(ROW_BYTES):
            raise ValueError("Board descender needs more vertical room: " + character)
        result[offset : offset + GLYPH_BYTES] = bytes(ROW_BYTES) + record[:-ROW_BYTES]
    return bytes(result)


def patch_board_baseline(path="3_patched/DATA/pr.bin"):
    glyphs = load_glyphs("tools/TableTool/baka_table.csv")
    size = FONT_COUNT * GLYPH_BYTES
    with Path(path).open("r+b") as output:
        output.seek(FONT_OFFSET)
        font = output.read(size)
        fixed = align_descenders(font, glyphs)
        output.seek(FONT_OFFSET)
        output.write(fixed)
