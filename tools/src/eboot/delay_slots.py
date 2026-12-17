"""Check emitted EBOOT/PR delay slots using Armips and ELF code ranges."""

import hashlib
import json
import re
import struct
from collections import defaultdict
from pathlib import Path

EBOOT_BASE = 0x08803F40
PR_BASE = 0x098F4000
OBJECTS = (
    "tools/src/eboot/test.o",
    "tools/src/subtitles/generated/runtime.o",
    "tools/src/pr/generated/modal_runtime.o",
    "tools/src/pr/generated/sale_ui.o",
)


def control_transfer(word):
    op, rs, rt, fn = word >> 26, word >> 21 & 31, word >> 16 & 31, word & 63
    return (
        op in (2, 3, 4, 5, 6, 7, 20, 21, 22, 23)
        or op == 1
        and rt in (0, 1, 2, 3, 16, 17, 18, 19)
        or op == 0
        and fn in (8, 9)
        or op in (16, 17, 18)
        and rs == 8
    )


def simple_slot(word):
    """Conservative policy: integer ALU and ordinary GPR loads/stores only."""
    op, fn = word >> 26, word & 63
    return (
        word == 0
        or op == 0
        and fn in (0, 2, 3, 4, 6, 7, 10, 11, 33, 35, 36, 37, 38, 39, 42, 43)
        or op
        in (9, 10, 11, 12, 13, 14, 15, 32, 33, 34, 35, 36, 37, 38, 40, 41, 42, 43, 46)
    )


def branch_signature(word):
    # Relinking changes branch targets, not their opcode or compare registers.
    return word & (
        0xFC000000
        if word >> 26 in (2, 3)
        else 0xFFFFFFFF if word >> 26 == 0 else 0xFFFF0000
    )


def read_listing(path):
    code, groups = {}, defaultdict(list)
    for line in Path(path).read_text(encoding="utf-8-sig").splitlines():
        match = re.match(r"^([0-9A-F]{8})\s+(.+?)\s+; (.+) line (\d+)$", line)
        if not match:
            continue
        address, asm = int(match[1], 16), match[2].strip()
        if address == 0xFFFFFFFF or asm.startswith(".") or asm.endswith(":"):
            continue
        source = match[3].replace("\\", "/")
        if "/tools/" not in source:
            raise ValueError("Unknown assembly source in delay-slot listing: " + source)
        source = "tools/" + source.rsplit("/tools/", 1)[1]
        origin = dict(source=source, line=int(match[4]), asm=asm, compiled=False)
        if address in code:
            raise ValueError(
                "Overlapping instruction writes in assembly listing: %08X" % address
            )
        code[address] = origin
        groups[source, origin["line"]].append(address)
    if not code:
        raise ValueError("Armips instruction listing is empty")
    return code, groups


def symbol_addresses(path):
    result = {}
    for line in Path(path).read_text(encoding="utf-8-sig").splitlines():
        match = re.match(r"^([0-9A-F]{8}) ([^,\s]+)(?:,[0-9A-F]+)?$", line)
        if match and not match[2].startswith("."):
            result[match[2]] = int(match[1], 16)
    return result


def imported_sections(path, linked_symbols):
    blob = Path(path).read_bytes()
    if blob[:6] != b"\x7fELF\x01\x01" or struct.unpack_from("<H", blob, 18)[0] != 8:
        raise ValueError("Imported delay-slot input must be ELF32 little-endian MIPS")
    offset = struct.unpack_from("<I", blob, 32)[0]
    stride, count = struct.unpack_from("<HH", blob, 46)
    if stride != 40 or offset + count * stride > len(blob):
        raise ValueError("Invalid imported ELF section headers")
    sections = [
        struct.unpack_from("<10I", blob, offset + i * stride) for i in range(count)
    ]
    anchors, functions = defaultdict(set), defaultdict(list)
    for section in sections:
        if section[1] != 2:
            continue
        strings_section = sections[section[6]]
        strings = blob[strings_section[4] : strings_section[4] + strings_section[5]]
        if section[9] != 16:
            raise ValueError("Unsupported ELF symbol stride")
        for at in range(section[4], section[4] + section[5], 16):
            name, value, size, info, _, index = struct.unpack_from("<IIIBBH", blob, at)
            name = strings[name : strings.index(0, name)].decode("utf-8")
            if index >= count:
                continue
            if info & 15 == 2 and size:
                functions[index].append(dict(name=name, offset=value, bytes=size))
            if info >> 4 in (1, 2) and name in linked_symbols:
                anchors[index].add(linked_symbols[name] - value)
    result = []
    for index, section in enumerate(sections):
        if not section[2] & 4 or not section[5]:
            continue
        if len(anchors[index]) != 1 or section[5] % 4:
            raise ValueError(
                "Cannot locate complete imported executable section: " + str(path)
            )
        base = next(iter(anchors[index]))
        result.append(
            dict(
                path=str(path).replace("\\", "/"),
                address=base,
                bytes=section[5],
                functions=functions[index],
                sha256=hashlib.sha256(blob).hexdigest(),
            )
        )
    if not result:
        raise ValueError(
            "Imported object has no located executable sections: " + str(path)
        )
    return result


def review_key(address, branch, slot):
    if branch["source"] == "original":
        return "native:%08X" % address
    return "%s:%d" % (branch["source"], branch["line"])


def audit_delay_slots(
    listing,
    symbols,
    eboot="3_patched/SYSDIR/EBOOT.BIN",
    pr="3_patched/DATA/pr.bin",
    policy="scripts/delay_slot_policy.json",
    report="3_patched/previews/delay-slots/audit.json",
):
    code, groups = read_listing(listing)
    linked = symbol_addresses(symbols)
    objects = []
    for path in OBJECTS:
        for section in imported_sections(path, linked):
            for address in range(
                section["address"], section["address"] + section["bytes"], 4
            ):
                if address in code:
                    raise ValueError(
                        "Imported executable code overlaps assembly: %08X" % address
                    )
                code[address] = dict(source=path, line=0, asm="compiled", compiled=True)
            objects.append(section)
    images = [(EBOOT_BASE, Path(eboot).read_bytes()), (PR_BASE, Path(pr).read_bytes())]

    def word(address):
        for base, blob in images:
            if base <= address and address + 4 <= base + len(blob) and address % 4 == 0:
                return struct.unpack_from("<I", blob, address - base)[0]
        raise ValueError("Unmapped or unaligned delay-slot instruction: %08X" % address)

    # A one-word patch may itself occupy an unchanged original branch's slot.
    # Include that predecessor even though it is absent from the source listing.
    for address in list(code):
        if 0x08804004 <= address < 0x08930000 and control_transfer(word(address - 4)):
            code.setdefault(
                address - 4,
                dict(
                    source="original", line=0, asm="native predecessor", compiled=False
                ),
            )
    reviews = json.loads(Path(policy).read_text(encoding="utf-8"))
    approved = reviews["reviewed_non_nop_slots"]
    reasons = reviews["review_reasons"]
    checked, findings, seen = [], [], set()
    for address, origin in sorted(code.items()):
        branch = word(address)
        if not control_transfer(branch):
            continue
        slot_address, slot_word = address + 4, word(address + 4)
        slot = code.get(
            slot_address,
            dict(source="original", line=0, asm="native inherited", compiled=False),
        )
        row = dict(
            address=address,
            branch_word=branch,
            branch=origin,
            slot_word=slot_word,
            slot=slot,
        )
        checked.append(row)
        errors = []
        if control_transfer(slot_word):
            errors.append("control transfer in a delay slot")
        if not simple_slot(slot_word):
            errors.append("slot is not a simple integer ALU/load/store instruction")
        if slot["line"] and any(
            a > slot_address for a in groups[slot["source"], slot["line"]]
        ):
            errors.append("multi-instruction source operation crosses the delay slot")
        if (
            branch >> 26 == 0
            and branch & 63 == 9
            and branch >> 21 & 31 == branch >> 11 & 31
        ):
            errors.append("JALR target and link registers alias")
        if slot_word and not origin["compiled"]:
            key = review_key(address, origin, slot)
            seen.add(key)
            expected = approved.get(key)
            if (
                not expected
                or expected["slot_word"] != slot_word
                or expected["branch_signature"] != branch_signature(branch)
                or not reasons.get(expected.get("reason"))
            ):
                errors.append(
                    "non-NOP handwritten/inherited slot needs explicit review: " + key
                )
        if errors:
            findings.append(dict(row, errors=errors))
    unused = sorted(set(approved) - seen)
    if unused:
        findings.append(
            dict(
                errors=["Reviewed slots disappeared; review the source/policy change"],
                keys=unused,
            )
        )
    digest = hashlib.sha256()
    for address in sorted(code):
        digest.update(struct.pack("<II", address, word(address)))
    result = dict(
        instructions=len(code),
        branches=len(checked),
        non_nop_slots=sum(row["slot_word"] != 0 for row in checked),
        reviewed_handwritten_or_inherited_slots=len(seen),
        imported_executable_sections=objects,
        code_sha256=digest.hexdigest(),
        eboot_sha256=hashlib.sha256(images[0][1]).hexdigest(),
        pr_sha256=hashlib.sha256(images[1][1]).hexdigest(),
        slots=checked,
        findings=findings,
        physical_psp_tested=False,
    )
    target = Path(report)
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    if findings:
        raise ValueError(
            "Unsafe or unreviewed Allegrex delay slots; see " + str(target)
        )
    print(
        "Delay-slot audit: %d emitted instructions, %d branches; all slots checked"
        % (len(code), len(checked))
    )
    return result
