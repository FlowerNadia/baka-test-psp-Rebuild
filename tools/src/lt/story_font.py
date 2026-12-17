"""Compile Latin story glyphs with shared baselines and native byte advances."""

import numpy as np
from PIL import Image

from tools.src.sc.text_layout import ASCII_GLYPHS
from tools.src.union.latin_raster import LatinRasterFont

GLYPH_BYTES = 0x5C
ROW_BYTES = 5
CELL_SIZE = 18
BITMAP_BYTES = CELL_SIZE * ROW_BYTES
BASELINE = 15
ORIGIN_X = 1
FONT_PATH = "tools/src/eboot/FOT-RodinWanpaku Pro M.otf"


def compile_story_latin(font, font_path=FONT_PATH):
    if len(font) < (max(ASCII_GLYPHS.values()) + 1) * GLYPH_BYTES:
        raise ValueError("Incomplete native story font")
    face = LatinRasterFont(font_path, CELL_SIZE)
    result = bytearray(font)
    for character, glyph in ASCII_GLYPHS.items():
        image = Image.new("L", (CELL_SIZE, CELL_SIZE))
        face.paint(image, character, ORIGIN_X, BASELINE)
        # Native blits address packed 4bpp output in bytes. Preserve bearings
        # and round natural advances UP to that two-pixel address unit.
        bearing, top, natural_advance, pixels = face.glyph(character)
        ink_right = ORIGIN_X + bearing + pixels.shape[1] if pixels.size else 0
        advance = (max(ink_right, natural_advance) + 1) // 2
        if ORIGIN_X + bearing < 0 or not 1 <= advance <= 255:
            raise ValueError(
                "Latin story glyph exceeds native cell: " + repr(character)
            )
        coverage = ((np.asarray(image, dtype=np.uint16) * 3 + 127) // 255).astype(
            np.uint8
        )
        record = bytearray(BITMAP_BYTES)
        for y in range(CELL_SIZE):
            for x in range(CELL_SIZE):
                record[y * ROW_BYTES + x // 4] |= int(coverage[y, x]) << ((x % 4) * 2)
        offset = glyph * GLYPH_BYTES
        result[offset : offset + BITMAP_BYTES] = record
        # Byte 90 belongs to the native record. Only byte 91 is the VWF pen.
        result[offset + 91] = advance
    return bytes(result)
