import struct
from pathlib import Path


def fix_disabled_call_relocation(original_path, patched_path):
    original = Path(original_path).read_bytes()
    patched = bytearray(Path(patched_path).read_bytes())
    if original[:6] != b"\x7fELF\x01\x01" or len(patched) != len(original):
        raise ValueError("Unsupported EBOOT layout for relocation repair")
    header_offset = struct.unpack_from("<I", original, 28)[0]
    header_size, header_count = struct.unpack_from("<HH", original, 42)
    segments = [
        struct.unpack_from("<8I", original, header_offset + index * header_size)
        for index in range(header_count)
    ]
    disabled = {0x0887D15C, 0x0883DC64}
    matches = []
    for relocation in segments:
        if relocation[0] != 0x700000A0:
            continue
        for entry_offset in range(relocation[1], relocation[1] + relocation[4], 8):
            offset, info = struct.unpack_from("<II", original, entry_offset)
            segment_index = info >> 8 & 255
            if segment_index >= len(segments):
                raise ValueError("Invalid PRX relocation segment")
            segment = segments[segment_index]
            address = 0x08804000 + segment[2] + offset
            if address not in disabled:
                continue
            position = segment[1] + offset
            original_word = struct.unpack_from("<I", original, position)[0]
            patched_word = struct.unpack_from("<I", patched, position)[0]
            if info & 255 != 4 or original_word >> 26 != 3 or patched_word != 0:
                raise ValueError("Disabled render call does not match its relocation")
            struct.pack_into("<I", patched, entry_offset + 4, info & ~255)
            matches.append(address)
    if set(matches) != disabled or len(matches) != len(disabled):
        raise ValueError(
            "Expected exactly the obsolete map-render and movement-prefix relocations"
        )
    Path(patched_path).write_bytes(patched)
