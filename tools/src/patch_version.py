"""One translation version for the native title badge and PSP title metadata."""

import json
import re
import struct
from pathlib import Path


def version_spec():
    spec = json.loads(Path("scripts/patch_version.json").read_text(encoding="utf-8"))
    if not re.fullmatch(r"\d+\.\d+(?:pre\d*|rc\d*|\.\d+)?", spec["version"]):
        raise ValueError("Invalid translation version")
    if spec["atlas_cell"] != [0, 176, 64, 16] or spec["title_screen"] != [406, 8]:
        raise ValueError("Version badge requires a reviewed native layout")
    return spec


def version_label():
    spec = version_spec()
    return spec["label"].format(version=spec["version"])


def iso_member(iso, member):
    """Read one ordinary ISO9660 member without modifying the source disc."""
    iso.seek(16 * 2048)
    volume = iso.read(2048)
    if volume[1:6] != b"CD001":
        raise ValueError("Original game ISO has no ISO9660 primary volume")
    directory = (
        struct.unpack_from("<I", volume, 158)[0],
        struct.unpack_from("<I", volume, 166)[0],
    )
    for part in member.split("/"):
        iso.seek(directory[0] * 2048)
        data = iso.read(directory[1])
        offset, found = 0, None
        while offset < len(data):
            length = data[offset]
            if not length:
                offset = (offset // 2048 + 1) * 2048
                continue
            record = data[offset : offset + length]
            name = (
                record[33 : 33 + record[32]]
                .split(b";")[0]
                .decode("ascii", errors="replace")
            )
            if name.upper() == part.upper():
                found = (
                    struct.unpack_from("<I", record, 2)[0],
                    struct.unpack_from("<I", record, 10)[0],
                )
                break
            offset += length
        if found is None:
            raise ValueError("Original ISO member not found: " + member)
        directory = found
    iso.seek(directory[0] * 2048)
    return iso.read(directory[1])


def build_version_metadata(
    original_iso="0_iso/Baka_to_Test_to_Shoukanjuu_Portable_JPN.iso",
):
    spec = version_spec()
    with Path(original_iso).open("rb") as original:
        source = iso_member(original, "PSP_GAME/PARAM.SFO")
    data = bytearray(source)
    if source[:4] != b"\0PSF":
        raise ValueError("Unexpected PSP PARAM.SFO")
    keys, values, count = struct.unpack_from("<III", source, 8)
    matches = 0
    for i in range(count):
        at = 20 + i * 16
        key_offset, kind, length, capacity, value_offset = struct.unpack_from(
            "<HHIII", source, at
        )
        key = source[keys + key_offset : source.index(0, keys + key_offset)].decode(
            "ascii"
        )
        if key != "TITLE":
            continue
        if kind != 0x204:
            raise ValueError("PSP TITLE is not a UTF-8 string")
        title = (
            spec["game_title"].format(version=spec["version"]).encode("utf-8") + b"\0"
        )
        if len(title) > capacity:
            raise ValueError("Versioned PSP title exceeds its source capacity")
        start = values + value_offset
        data[start : start + capacity] = title.ljust(capacity, b"\0")
        struct.pack_into("<I", data, at + 4, len(title))
        matches += 1
    if matches != 1 or len(data) != len(source):
        raise ValueError("PSP TITLE edit changed the SFO structure")
    output = Path("3_patched/PARAM.SFO")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(data)
    return output
