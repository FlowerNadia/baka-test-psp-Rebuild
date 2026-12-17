import glob
import gzip
import io
import json
import os
import struct
from pathlib import Path

from tools.src.text import catalog
from tools.src.union.battle_names import compile_battle_names, validate_nameplate_ink
from tools.src.union.blackboard import (
    compile_blackboard,
    load_spec as load_blackboard_spec,
)
from tools.src.union.board_banners import compile_event_notices
from tools.src.union.board_graphics import (
    compile_banners,
    compile_hud,
    compile_profile_subject,
    compile_tile_labels,
    isolate_start_prompt,
    load_board_text,
    load_card_banner,
)
from tools.src.union.board_labels import compile_subjects
from tools.src.union.card_faces import compile_card_faces
from tools.src.union.indexed_texture import (
    read_indexed_texture,
    read_original_pixels,
    select_shared_pixels,
)
from tools.src.union.options_menu import compile_options
from tools.src.union.original_art import restore_original_mandarin
from tools.src.union.ranking_names import compile_ranking_names
from tools.src.union.rule_panels import compile_rule_panel
from tools.src.union.selection_name_lines import compile_selection_screen
from tools.src.union.startup_disclaimer import compile_disclaimer
from tools.src.union.startup_warning import compile_warning
from tools.src.union.viewer_labels import (
    compile_viewer_background,
    compile_viewer_labels,
)

group1_ptr_offset = 0x12D798
group1_sizes = {
    1000: 0x20,
    1001: 0x20,
    1002: 0x20,
    1003: 0x20,
    1004: 0x23,
    1005: 0x25,
    1006: 0x25,
    1007: 0x25,
    1008: 0x23,
    1009: 0x23,
    1010: 0x24,
    1011: 0x26,
    1012: 0x25,
    1013: 0x23,
    1014: 0x23,
    1015: 0x23,
    1016: 0x25,
    1017: 0x27,
    1018: 0x27,
    1019: 0x22,
    1020: 0x21,
    1021: 0x22,
    1022: 0x21,
    1023: 0x24,
    1024: 0x22,
    1025: 0x20,
    1026: 0x20,
    1027: 0x20,
    1028: 0x20,
    1029: 0x20,
    1030: 0x1F,
    1031: 0x20,
    1032: 0x20,
    1033: 0x20,
    1034: 0x20,
    1035: 0x21,
    1036: 0x21,
    1037: 0x22,
    1038: 0x21,
    1039: 0x21,
    1040: 0x21,
    1041: 0x21,
    1042: 0x21,
    1043: 0x25,
    1044: 0x23,
    1045: 0x23,
    1046: 0x24,
    1047: 0x24,
    1048: 0x26,
    1049: 0x25,
    1050: 0x28,
    1051: 0x2D,
    1052: 0x28,
    1053: 0x25,
    1054: 0x21,
    1055: 0x22,
    1056: 0x29,
    1057: 0x28,
    1058: 0x29,
    1059: 0x26,
    1060: 0x25,
    1061: 0x23,
    1062: 0x29,
    1063: 0x2E,
    1064: 0x2E,
    1065: 0x22,
    1066: 0x22,
    1067: 0x22,
    1068: 0x2A,
    1069: 0x2A,
    1070: 0x28,
    1071: 0x23,
    1072: 0x10,
    1073: 0x07,
    1074: 0x2E,
    1075: 0x09,
    1076: 0x05,
    1077: 0x06,
    1078: 0x06,
    1079: 0x19,
    1080: 0x21,
    1081: 0x23,
    1082: 0x34,
    1083: 0x25,
    1084: 0x20,
    1085: 0x19,
    1086: 0x2D,
    1087: 0x29,
    1088: 0x28,
    1089: 0x2F,
    1090: 0x28,
    1091: 0x2E,
    1092: 0x22,
    1093: 0x2A,
    1094: 0x27,
    1095: 0x27,
    1096: 0x04,
    1097: 0x04,
    1098: 0x06,
    1099: 0x07,
    1100: 0x05,
    1101: 0x07,
    1102: 0x06,
    1103: 0x05,
    1104: 0x08,
}
group2_ptr_offset = 0x12D93C
group2_sizes = {
    1105: 0x1B,
    1106: 0x26,
    1107: 0x1F,
    1108: 0x15,
    1109: 0x1E,
    1110: 0x1E,
    1111: 0x16,
    1112: 0x16,
    1113: 0x26,
    1114: 0x1D,
    1115: 0x1D,
    1116: 0x21,
    1117: 0x17,
    1118: 0x16,
    1119: 0x0F,
    1120: 0x13,
    1121: 0x10,
    1122: 0x0F,
    1123: 0x10,
    1124: 0x10,
    1125: 0x0D,
    1126: 0x0C,
    1127: 0x12,
    1128: 0x0F,
    1129: 0x0F,
    1130: 0x10,
    1131: 0x0E,
    1132: 0x0F,
    1133: 0x10,
    1134: 0x16,
    1135: 0x13,
    1136: 0x0D,
    1137: 0x13,
    1138: 0x13,
    1139: 0x11,
    1140: 0x10,
    1141: 0x12,
    1142: 0x10,
    1143: 0x10,
    1144: 0x10,
    1145: 0x10,
    1146: 0x11,
}
group3_ptr_offset = 0x144570
group3_sizes = {
    1147: 0x00CC,
    1148: 0x0001,
    1149: 0x0028,
    1150: 0x0057,
    1151: 0x005B,
    1152: 0x00AB,
    1153: 0x001E,
    1154: 0x005B,
    1155: 0x001D,
    1156: 0x0001,
    1157: 0x0075,
    1158: 0x002D,
    1159: 0x0033,
    1160: 0x0078,
    1161: 0x018C,
    1162: 0x0125,
    1163: 0x0080,
    1164: 0x0206,
    1165: 0x01C5,
    1166: 0x0280,
    1167: 0x01B7,
    1168: 0x015E,
    1169: 0x021B,
    1170: 0x0197,
    1171: 0x0161,
    1172: 0x0028,
}


def calc_checksum(f):
    s = f.tell()
    f.seek(0)
    p1 = 0x11111111
    p2 = 0x11111111
    p3 = 0x11111111
    p4 = 0x11111111
    m = 0xFFFFFFFF
    s -= 16
    while s > 0:
        a1 = int.from_bytes(f.read(4), byteorder="little")
        a2 = int.from_bytes(f.read(4), byteorder="little")
        a3 = int.from_bytes(f.read(4), byteorder="little")
        a4 = int.from_bytes(f.read(4), byteorder="little")
        p1 += a1
        p1 = p1 & m
        if p1 < a1:
            p2 += 1 + a2
        else:
            p2 += 0 + a2
        p2 = p2 & m
        p3 += a3
        p3 = p3 & m
        if p3 < a3:
            p4 += 1 + a4
        else:
            p4 += 0 + a4
        p4 = p4 & m
        s -= 16
    # print("%x %x %x %x" % (p1, p2, p3, p4))
    return struct.pack("<IIII", p1, p2, p3, p4)


def make_pixel(chunk, ref, dsizes, binary):
    if chunk != len(dsizes) or ref < 4 + (chunk + 1) * 4:
        raise ValueError("Invalid texture chunk table")
    ret = io.BytesIO()
    ret.write(struct.pack("<I", chunk))
    binary_compressed = io.BytesIO()
    for size in dsizes:
        chunk_bytes = binary.read(size)
        if len(chunk_bytes) != size:
            raise ValueError("Texture payload is shorter than its chunk table")
        ret.write(struct.pack("<I", binary_compressed.tell() + ref))
        binary_compressed.write(struct.pack("<IIII", size, 0, 0, 0))
        binary_compressed.write(gzip.compress(chunk_bytes, compresslevel=9, mtime=0))
        align = -binary_compressed.tell() % 16
        if align:
            binary_compressed.write(b"\x00" * align)
    if binary.read(1):
        raise ValueError("Texture payload is longer than its chunk table")
    ret.write(struct.pack("<I", binary_compressed.tell() + ref))
    align = -binary_compressed.tell() % 16
    if align:
        binary_compressed.write(b"\x00" * align)
    ret.seek(ref)
    ret.write(binary_compressed.getbuffer())
    # The outer checksum must have its own storage. An exactly aligned
    # compressed stream otherwise loses its final gzip trailer to this write.
    ret.write(b"\x00" * 16)
    align = -ret.tell() % 0x800
    if align:
        ret.write(b"\x00" * align)
    checksum = calc_checksum(ret)
    ret.seek(-16, 2)
    ret.write(checksum)
    ret.seek(0)
    return ret.read()


def replace_pixel_planes(original, metadata, changes):
    """Replace planes in place, leaving palette and resource offsets unchanged."""
    output = bytearray(original)
    for index, pixels in changes.items():
        info = metadata["content"]["pixel"][index]
        packed = make_pixel(
            info["chunk"],
            info["chunk_offset"][0],
            info["gzip_dsizes"],
            io.BytesIO(pixels),
        )
        if len(packed) > info["size"]:
            raise ValueError("Texture plane needs relocation: %d" % index)
        output[info["offset"] : info["offset"] + info["size"]] = packed + bytes(
            info["size"] - len(packed)
        )
    stream = io.BytesIO(output)
    stream.seek(0, 2)
    output[-16:] = calc_checksum(stream)
    return bytes(output)


def pack_card_faces(original, metadata, text, preview=None):
    changes = compile_card_faces(original, metadata, text, preview=preview)
    return replace_pixel_planes(original, metadata, changes)


def pack_battle_names(original, metadata, preview=None):
    validate_nameplate_ink(original, metadata)
    palette = metadata["content"]["pallete"][1]
    info = metadata["content"]["pixel"][1]
    colors = original[palette["offset"] : palette["offset"] + palette["size"]]
    pixels = compile_battle_names(
        read_original_pixels(original, info), colors, preview=preview
    )
    pixels = compile_event_notices(
        pixels, colors, 1161, preview="3_patched/previews/remaining-ui"
    )
    return replace_pixel_planes(original, metadata, {1: pixels})


def pack_resource(original, metadata, palette_data, pixel_data, source_name):
    palettes = metadata["content"]["pallete"]
    pixels = metadata["content"]["pixel"]
    pointer_data = None
    out = io.BytesIO(original if metadata["ptr_offset"] is None else b"")
    if metadata["ptr_offset"] is None:
        for palette, data in zip(palettes, palette_data):
            out.seek(palette["offset"])
            out.write(data)
        for pixel in pixels:
            data = pixel_data[pixel["offset"]]
            later_offsets = [
                entry["offset"]
                for entry in palettes + pixels
                if entry["offset"] > pixel["offset"]
            ]
            if later_offsets and pixel["offset"] + len(data) > min(later_offsets):
                raise ValueError("Texture needs relocation: " + source_name)
            original_end = pixel["offset"] + pixel["chunk_offset"][-1]
            if not later_offsets and any(original[original_end:-16]):
                raise ValueError("Unmapped data follows texture: " + source_name)
            out.seek(pixel["offset"])
            out.write(data)
    else:
        offsets = []
        for data in palette_data:
            offsets.append(out.tell())
            out.write(data)
        for data in pixel_data.values():
            offsets.append(out.tell())
            out.write(data)
            out.write(b"\x00" * (-out.tell() % 0x1000))
        pointer_data = struct.pack("<{}I".format(len(offsets)), *offsets)
    out.seek(0, 2)
    if out.tell() % 0x800:
        raise ValueError("Unaligned union member: " + source_name)
    checksum = calc_checksum(out)
    out.seek(-16, 2)
    out.write(checksum)
    return out.getvalue(), pointer_data


def cgs_insert():
    outputs = {}
    pointer_updates = []
    tile_labels, ordinals = load_board_text()
    card_banner = load_card_banner()
    ui_text = catalog()
    subject_heading = ui_text["ui_strong_subjects"]
    blackboard_spec = load_blackboard_spec()
    for js in sorted(glob.glob("2_translated/cgs/*.json")):
        with open(js, "rb") as metadata:
            info = json.load(metadata)
        union_index = int(os.path.basename(js[:-5]))
        with open("1_extracted/union/{:05d}.bin".format(union_index), "rb") as source:
            original = source.read()
        palettes = info["content"]["pallete"]
        pixels = info["content"]["pixel"]
        if len(palettes) != len(pixels):
            raise ValueError("Palette/texture count mismatch: {}".format(js))
        converted = []
        shared = {}
        for pixel_index, (palette_info, pixel) in enumerate(zip(palettes, pixels), 1):
            path = "2_translated/cgs/{}_{:02d}.png".format(union_index, pixel_index)
            original_palette = original[
                palette_info["offset"] : palette_info["offset"] + palette_info["size"]
            ]
            if (
                union_index in (1072, 1073, 1074, 1103, 1104) and pixel_index == 1
            ) or union_index == 1149:
                # The editable rules replace the legacy PNG as the source.
                palette_bytes = original_palette
                pixel_bytes = read_original_pixels(original, pixel)
            else:
                palette_bytes, pixel_bytes = read_indexed_texture(
                    path, palette_info, pixel, original_palette
                )
            if union_index == 1160 and pixel_index == 3:
                palette_bytes = original_palette
            converted.append(palette_bytes)
            shared.setdefault(pixel["offset"], []).append((path, pixel_bytes))
        packed = {}
        for image_index, pixel in enumerate(pixels, 1):
            if pixel["offset"] in packed:
                continue
            selected = select_shared_pixels(
                shared[pixel["offset"]], read_original_pixels(original, pixel)
            )
            palette = converted[image_index - 1]
            match (union_index, image_index):
                case (1072 | 1073, 1):
                    selected = compile_rule_panel(
                        selected,
                        palette,
                        union_index,
                        preview="3_patched/previews/remaining-ui",
                    )
                case (1074, 1):
                    selected = compile_blackboard(
                        selected, palette, blackboard_spec, preview="4_build/blackboard"
                    )
                case (1103, 1):
                    selected = compile_disclaimer(
                        selected, palette, preview="4_build/startup"
                    )
                case (1149, 2):
                    selected = compile_options(
                        selected, palette, preview="4_build/options"
                    )
                case (1104, 1):
                    selected = compile_warning(
                        selected, palette, preview="4_build/startup-warning"
                    )
                case (1152, 11):
                    selected = compile_viewer_background(
                        selected, palette, preview="3_patched/previews/viewer"
                    )
                case (1152, 12):
                    selected = compile_viewer_labels(
                        selected, palette, preview="3_patched/previews/viewer"
                    )
                case (1147, 2):
                    selected = isolate_start_prompt(selected, palette)
                case (1160, 1):
                    palette_info = palettes[0]
                    original_palette = original[
                        palette_info["offset"] : palette_info["offset"]
                        + palette_info["size"]
                    ]
                    selected = restore_original_mandarin(
                        selected,
                        converted[0],
                        read_original_pixels(original, pixel),
                        original_palette,
                    )
                case (1160, 3):
                    selected = compile_tile_labels(
                        selected, 256, 72, palette, tile_labels
                    )
                case (1160, 4):
                    selected = compile_hud(selected, converted[3:5], ordinals)
                case (1160, 7):
                    selected = compile_banners(selected, palette, card_banner)
                case (1157, 5):
                    selected = compile_profile_subject(
                        selected, palette, subject_heading
                    )
                case (1158, 2):
                    selected = compile_ranking_names(
                        selected, palette, preview="4_build/ranking-names"
                    )
                case (1157, 2):
                    selected = compile_selection_screen(selected, palette)
                case (1160, 10):
                    selected = compile_subjects(
                        selected, palette, preview="4_build/board-labels"
                    )
            if union_index == 1149 and image_index == 2:
                packed[pixel["offset"]] = make_pixel(
                    8, 48, [32768] * 8, io.BytesIO(selected)
                )
            elif union_index == 1160 and image_index == 10:
                packed[pixel["offset"]] = make_pixel(
                    2, 16, [32768] * 2, io.BytesIO(selected)
                )
            else:
                packed[pixel["offset"]] = make_pixel(
                    pixel["chunk"],
                    pixel["chunk_offset"][0],
                    pixel["gzip_dsizes"],
                    io.BytesIO(selected),
                )
        data, pointer_data = pack_resource(original, info, converted, packed, js)
        outputs[union_index] = data
        if pointer_data is not None:
            pointer_updates.append((info["ptr_offset"], pointer_data))
    if 1161 in outputs:
        raise ValueError("Battle atlas has two competing insertion sources")
    original_layouts = json.loads(Path("tools/src/union/cgs.json").read_text())
    battle_meta = original_layouts["1161"]
    outputs[1161] = pack_battle_names(
        Path("1_extracted/union/01161.bin").read_bytes(),
        battle_meta,
        preview="4_build/battle-names",
    )
    card_meta = original_layouts["1163"]
    card_original = Path("1_extracted/union/01163.bin").read_bytes()
    if 1163 in outputs:
        raise ValueError("Card faces have two competing insertion sources")
    outputs[1163] = pack_card_faces(
        card_original, card_meta, ui_text, preview="4_build/card-faces"
    )
    for table_offset, original_sizes in [
        (group1_ptr_offset, group1_sizes),
        (group2_ptr_offset, group2_sizes),
        (group3_ptr_offset, group3_sizes),
    ]:
        sector_offset = 0
        table = bytearray()
        for union_index, original_size in original_sizes.items():
            sector_size = (
                len(outputs[union_index]) // 0x800
                if union_index in outputs
                else original_size
            )
            table.extend(struct.pack("<HH", sector_offset, sector_size))
            sector_offset += sector_size
        pointer_updates.append((table_offset, table))
    with open("3_patched/SYSDIR/EBOOT.BIN", "r+b") as eboot:
        os.makedirs("2_translated/union", exist_ok=True)
        for filename in glob.glob("2_translated/union/*.bin"):
            os.remove(filename)
        for union_index, data in outputs.items():
            with open(
                "2_translated/union/{:05d}.bin".format(union_index), "wb"
            ) as output:
                output.write(data)
        for offset, data in pointer_updates:
            eboot.seek(offset)
            eboot.write(data)


if __name__ == "__main__":
    cgs_insert()
