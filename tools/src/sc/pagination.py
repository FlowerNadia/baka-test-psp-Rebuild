"""Paginate dialogue and relocate the scenario's three indexes.

FFFB waits for input and clears the box; FFF0 starts the next message.
Continuations use the native save/resume and backlog records.
"""

import struct
from bisect import bisect_right


def u32(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def checksum(data):
    data = bytearray(data)
    data.extend(b"\0" * ((-len(data) - 16) % 0x800))
    sums = [0x1111111111111111, 0x1111111111111111]
    for a, b in struct.iter_unpack("<QQ", data):
        sums[0] += a
        sums[1] += b
    return bytes(data) + struct.pack(
        "<QQ", *(value & 0xFFFFFFFFFFFFFFFF for value in sums)
    )


def paginate_scenario(data, pages, glyphs, rows=3):
    message_offset, count, choice_offset, choices = struct.unpack_from(
        "<4I", data, 0x80
    )
    if not count and not pages:
        return data, []
    if message_offset != 0x10 or set(pages) != set(range(count)):
        raise ValueError("Unexpected scenario message index")
    message_pointers = [u32(data, 0x90 + index * 4) for index in range(count)]
    choice_start = 0x80 + choice_offset
    choice_data = data[choice_start : choice_start + choices * 0x20] if choices else b""
    if choices and (
        choice_start < 0x90 + count * 4 or choice_start + len(choice_data) > 0x2000
    ):
        raise ValueError("Invalid choice index")
    used_end = choice_start + len(choice_data) if choices else 0x90 + count * 4
    if any(data[used_end:0x2000]):
        raise ValueError(
            "Unrecognized scenario header data; cannot extend message index"
        )
    edits, continuations = [], []
    next_id = count
    for index in range(count):
        page = pages[index]
        lines = page.group(3).rstrip("\n").split("\n")
        if len(lines) <= rows:
            continue
        start = 0x2000 + message_pointers[index]
        speaker = page.group(1).splitlines()[1]
        prefix = struct.pack(
            "<{}H".format(len(speaker) + 3),
            0xFFF0,
            index,
            *(glyphs[c] for c in speaker),
            0xFFFF
        )
        body = struct.pack(
            "<{}H".format(len(page.group(3))),
            *(0xFFFE if c == "\n" else glyphs[c] for c in page.group(3))
        )
        if data[start : start + len(prefix) + len(body)] != prefix + body:
            raise ValueError("Encoded source mismatch before pagination")
        first = start + len(prefix)
        replacement = bytearray()
        for part in range(0, len(lines), rows):
            if part:
                if next_id >= 0x1000:
                    raise ValueError("Continuation exceeds native message ID capacity")
                replacement.extend(struct.pack("<H", 0xFFFB))
                continuations.append((next_id, first, len(replacement), index))
                replacement.extend(struct.pack("<HH", 0xFFF0, next_id) + prefix[4:])
                next_id += 1
            text = "\n".join(lines[part : part + rows]) + "\n"
            replacement.extend(
                struct.pack(
                    "<{}H".format(len(text)),
                    *(0xFFFE if c == "\n" else glyphs[c] for c in text)
                )
            )
        edits.append((first, first + len(body), bytes(replacement)))
    if not edits:
        return data, []
    edits.sort()
    ends, deltas, total = [], [], 0
    for start, end, replacement in edits:
        total += len(replacement) - (end - start)
        ends.append(end)
        deltas.append(total)

    def moved(pointer):
        absolute = 0x2000 + pointer
        for start, end, _ in edits:
            if start < absolute < end:
                raise ValueError("An executable index points inside replaced dialogue")
        index = bisect_right(ends, absolute)
        return pointer + (deltas[index - 1] if index else 0)

    result, cursor = bytearray(), 0
    for start, end, replacement in edits:
        if start < cursor:
            raise ValueError("Overlapping scenario edits")
        result.extend(data[cursor:start])
        result.extend(replacement)
        cursor = end
    result.extend(data[cursor:-16])
    # Script labels at blob+0, message pointers at header+0x10, then choices.
    labels_size = u32(data, 0x2000)
    if (
        labels_size < 4
        or labels_size % 4
        or labels_size > min(message_pointers, default=len(data))
    ):
        raise ValueError("Invalid executable label table")
    for offset in range(0x2000, 0x2000 + labels_size, 4):
        struct.pack_into("<I", result, offset, moved(u32(data, offset)))
    pointers = [moved(pointer) for pointer in message_pointers]
    report = []
    for new_id, first, within, original_id in continuations:
        position = moved(first - 0x2000) + within
        pointers.append(position)
        if struct.unpack_from("<HH", result, 0x2000 + position) != (0xFFF0, new_id):
            raise ValueError("Continuation message index does not resolve")
        report.append({"id": new_id, "source_id": original_id, "offset": position})
    choice_data = bytearray(choice_data)
    for group in range(choices):
        for option in range(1, 8):
            offset = group * 0x20 + option * 4
            pointer = u32(choice_data, offset)
            if pointer:
                struct.pack_into("<I", choice_data, offset, moved(pointer))
    # Keep the existing persistent read-flag bitset: continuations alias their
    # source message through the matching native read/write hooks.
    flag_map = b"BKPG" + struct.pack("<HH", count, len(report))
    flag_map += struct.pack(
        "<{}H".format(len(report)), *(entry["source_id"] for entry in report)
    )
    metadata = (
        struct.pack("<{}I".format(len(pointers)), *pointers) + choice_data + flag_map
    )
    if 0x90 + len(metadata) > 0x2000:
        raise ValueError("Continuation indexes exceed reserved scenario header")
    result[0x90:0x2000] = metadata.ljust(0x2000 - 0x90, b"\0")
    struct.pack_into("<I", result, 0x84, len(pointers))
    struct.pack_into("<I", result, 0x88, 0x10 + len(pointers) * 4)
    return checksum(result), report
