"""Patch the resident font and UI, then update the resource checksum."""

import struct
from pathlib import Path

from tools.src.pr.board_font import patch_board_baseline
from tools.src.pr.copyright_footer import patch_copyright_footer
from tools.src.pr.resident_ui import patch_resident_ui

FONT_OFFSET = 0x32000
GLYPH_COUNT = 0x120
GLYPH_WIDTH = 16
GLYPH_HEIGHT = 14
ROW_BYTES = 4
GLYPH_BYTES = GLYPH_HEIGHT * ROW_BYTES


def align_font(source):
    output = bytearray(source)
    for glyph in range(GLYPH_COUNT):
        offset = glyph * GLYPH_BYTES
        rows = [
            [
                (source[offset + y * ROW_BYTES + x // 4] >> (2 * (x % 4))) & 3
                for x in range(GLYPH_WIDTH)
            ]
            for y in range(GLYPH_HEIGHT)
        ]
        columns = [x for x in range(GLYPH_WIDTH) if any(row[x] for row in rows)]
        if columns:
            left = columns[0]
            rows = [row[left:] + [0] * left for row in rows]
        for y, row in enumerate(rows):
            for start in range(0, GLYPH_WIDTH, 4):
                output[offset + y * ROW_BYTES + start // 4] = sum(
                    row[start + i] << (i * 2) for i in range(4)
                )
    return bytes(output)


def patch_pr():
    source = Path("0_original/DATA/pr.bin").read_bytes()
    path = Path("3_patched/DATA/pr.bin")  # Contains the assembled PR extension.
    resident = bytearray(path.read_bytes())
    end = FONT_OFFSET + GLYPH_COUNT * GLYPH_BYTES
    resident[FONT_OFFSET:end] = align_font(source[FONT_OFFSET:end])
    path.write_bytes(resident)
    patch_board_baseline()
    patch_resident_ui()
    patch_copyright_footer()

    resident = bytearray(path.read_bytes())
    if len(resident) != 0xB5800:
        raise ValueError("Resident allocation/read/checksum spans must be 0xB5800")
    lanes = [0x1111111111111111, 0x1111111111111111]
    for offset in range(0, len(resident) - 16, 16):
        for lane in range(2):
            lanes[lane] = (
                lanes[lane] + struct.unpack_from("<Q", resident, offset + lane * 8)[0]
            ) & 0xFFFFFFFFFFFFFFFF
    struct.pack_into("<2Q", resident, len(resident) - 16, *lanes)
    path.write_bytes(resident)


if __name__ == "__main__":
    patch_pr()
