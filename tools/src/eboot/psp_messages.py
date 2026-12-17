"""Native PSP dialog captions and save/install metadata."""

import hashlib
import json
import re
import struct
from pathlib import Path

import pandas as pd

BASE = 0x08804000 - 0xC0
POINTER_SLOTS = [0x0893F110 + i * 4 for i in range(3)] + [
    0x0893F724 + i * 4 for i in range(11)
]


def _text_sources(config_path):
    config = json.loads(Path(config_path).read_text(encoding="utf-8"))
    original = Path("1_extracted/EBOOT.BIN").read_bytes()
    if hashlib.sha256(original).hexdigest() != config["source_eboot_sha256"]:
        raise ValueError("PSP text source changed: " + config_path)
    sheet = pd.read_excel(
        "scripts/Baka__Test_Portable_Eboot_text.xlsx",
        sheet_name="UI additions",
        keep_default_na=False,
    )
    rows = {}
    for row in sheet.itertuples(index=False, name=None):
        if row[0] in rows:
            raise ValueError("Duplicate UI translation key: " + str(row[0]))
        rows[row[0]] = row
    return config, original, rows


def message_plan():
    config, original, catalog = _text_sources("scripts/psp_messages.json")
    records = config["messages"]
    if [r["pointer_slot"] for r in records] != POINTER_SLOTS:
        raise ValueError("All 14 PSP message pointers require explicit coverage")
    plan = []
    for record in records:
        address = (
            struct.unpack_from("<I", original, record["pointer_slot"] - BASE)[0]
            + 0x08804000
        )
        offset = address - BASE
        end = original.index(0, offset)
        japanese = original[offset:end].decode("utf-8")
        if (
            address != record["address"]
            or end - offset + 1 != record["source_bytes"]
            or japanese != record["original_japanese"]
        ):
            raise ValueError("PSP message pointer/source mismatch: " + record["key"])
        row = catalog.get(record["key"])
        if (
            row is None
            or row[1] != japanese
            or not isinstance(row[2], str)
            or not row[2].strip()
        ):
            raise ValueError(
                "Japanese or English PSP source is missing or empty: " + record["key"]
            )
        english = row[2]
        # These native format strings accept only the original integer arguments.
        if re.findall(r"%\w|%", english) != re.findall(r"%\w|%", japanese):
            raise ValueError("PSP message format arguments changed: " + record["key"])
        encoded = english.encode("utf-8") + b"\0"
        if (
            "\0" in english
            or len(encoded) > record["source_bytes"]
            or len(encoded) > 512
        ):
            raise ValueError(
                "PSP translation contains NUL or exceeds its byte limit: " + record["key"]
            )
        plan.append(
            dict(
                record,
                english=english,
                offset=offset,
                encoded=encoded.ljust(record["source_bytes"], b"\0"),
            )
        )
    return original, plan


def patch_psp_messages(path="3_patched/SYSDIR/EBOOT.BIN"):
    original, plan = message_plan()
    target = Path(path)
    data = bytearray(target.read_bytes())
    for record in plan:
        slot = record["pointer_slot"] - BASE
        if data[slot : slot + 4] != original[slot : slot + 4]:
            raise ValueError("PSP message pointer was changed by another patch")
        offset, size = record["offset"], record["source_bytes"]
        if data[offset : offset + size] != original[offset : offset + size]:
            raise ValueError(
                "PSP message source overlaps another patch: " + record["key"]
            )
        data[offset : offset + size] = record["encoded"]
    target.write_bytes(data)
    output = Path("3_patched/previews/psp-messages")
    output.mkdir(parents=True, exist_ok=True)
    report = [{k: v for k, v in record.items() if k != "encoded"} for record in plan]
    (output / "coverage.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(
        "Patched 14 PSP system messages"
    )


def patch_system_metadata(path="3_patched/SYSDIR/EBOOT.BIN"):
    spec, original, source = _text_sources("scripts/system_metadata.json")
    expected = [0x0893EE90, 0x0893EEC8, 0x0893EEE0, 0x0893F1F8, 0x0893F230, 0x0893F248]
    if [field["address"] for field in spec["fields"]] != expected:
        raise ValueError("All six PSP metadata fields require explicit coverage")
    data = bytearray(Path(path).read_bytes())
    report = []
    for field in spec["fields"]:
        at, size, slot = (
            field["address"] - BASE,
            field["source_bytes"],
            field["pointer_slot"] - BASE,
        )
        raw = original[at : at + size]
        if (
            raw[-1:] != b"\0"
            or raw[:-1].decode("utf-8") != field["original_japanese"]
            or data[at : at + size] != raw
            or data[slot : slot + 4] != original[slot : slot + 4]
            or struct.unpack_from("<I", original, slot)[0] + 0x08804000
            != field["address"]
        ):
            raise ValueError("PSP metadata source or pointer mismatch: " + field["key"])
        row = source.get(field["key"])
        if (
            not row
            or row[1] != field["original_japanese"]
            or not isinstance(row[2], str)
            or not row[2].strip()
        ):
            raise ValueError("Missing Japanese/English PSP metadata: " + field["key"])
        text = row[2]
        encoded = text.encode("utf-8") + b"\0"
        if "\0" in text or "%" in text or len(encoded) > size:
            raise ValueError(
                "PSP metadata contains NUL or % or exceeds its byte limit: " + field["key"]
            )
        data[at : at + size] = encoded.ljust(size, b"\0")
        report.append(dict(field, english=text))
    Path(path).write_bytes(data)
    folder = Path("3_patched/previews/system-metadata")
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "coverage.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(
        "Patched six PSP save/install metadata fields"
    )


if __name__ == "__main__":
    patch_psp_messages()
