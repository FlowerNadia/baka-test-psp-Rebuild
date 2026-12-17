"""Align the native packed font, then replace its Latin story glyphs."""

from pathlib import Path

from tools.src.lt.story_font import compile_story_latin

GLYPH_COUNT = 3494
GLYPH_BYTES = 92
GLYPH_SIZE = 18
ROW_BYTES = 5


def align_font(source):
    output = bytearray(source)
    for glyph in range(GLYPH_COUNT):
        offset = glyph * GLYPH_BYTES
        record = source[offset : offset + GLYPH_BYTES]
        rows = [
            [
                (record[y * ROW_BYTES + x // 4] >> (2 * (x % 4))) & 3
                for x in range(GLYPH_SIZE)
            ]
            for y in range(GLYPH_SIZE)
        ]
        columns = [x for x in range(GLYPH_SIZE) if any(row[x] for row in rows)]
        width = 2
        if columns:
            left = columns[0]
            width = columns[-1] - left + 1
            rows = [row[left:] + [0] * left for row in rows]
        for y, row in enumerate(rows):
            for start in range(0, GLYPH_SIZE, 4):
                output[offset + y * ROW_BYTES + start // 4] = sum(
                    row[x] << (2 * (x - start))
                    for x in range(start, min(start + 4, GLYPH_SIZE))
                )
        # Advances are byte offsets in the 4bpp destination texture.
        output[offset + 91] = (width + 1) // 2
    return bytes(output)


def patch_lt():
    print("patch lt.bin....")
    source = Path("0_original/DATA/lt.bin").read_bytes()
    output = Path("3_patched/DATA/lt.bin")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(compile_story_latin(align_font(source)))


if __name__ == "__main__":
    patch_lt()
