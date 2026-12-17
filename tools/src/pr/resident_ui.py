"""Compile resident UI artwork without renumbering either indexed palette."""

from pathlib import Path

import freetype
import numpy

from tools.src.text import catalog

FONT = "tools/src/eboot/FOT-RodinWanpaku Pro M.otf"


def glyph_run(text, font_width):
    face = freetype.Face(FONT)
    face.set_char_size(font_width, 13 * 64)
    pen, left, right, ascent, descent = 0, 0, 0, 0, 0
    glyphs = []
    if not isinstance(text, str) or not text.strip():
        raise ValueError("Resident UI translation is empty")
    for character in text:
        if not face.get_char_index(character):
            raise ValueError("Resident UI font cannot render {!r}".format(character))
        face.load_char(character)
        bitmap = face.glyph.bitmap
        values = numpy.array(bitmap.buffer, numpy.uint8).reshape(
            bitmap.rows, abs(bitmap.pitch)
        )[:, : bitmap.width]
        if bitmap.pitch < 0:
            values = values[::-1]
        x, top = pen + face.glyph.bitmap_left, face.glyph.bitmap_top
        left, right = min(left, x), max(right, x + bitmap.width)
        ascent, descent = max(ascent, top), max(descent, bitmap.rows - top)
        glyphs.append((x, top, values))
        pen += face.glyph.advance.x >> 6
    result = numpy.zeros((ascent + descent, right - left), numpy.uint8)
    for x, top, values in glyphs:
        if values.size:
            destination = result[
                ascent - top : ascent - top + values.shape[0],
                x - left : x - left + values.shape[1],
            ]
            numpy.maximum(destination, values, out=destination)
    return result


def render_cell(text, width, centered=True):
    for font_width in range(14 * 64, 7 * 64 - 1, -8):
        ink = glyph_run(text, font_width)
        if ink.shape[0] <= 14 and ink.shape[1] <= width - 2:
            result = numpy.zeros((16, width), numpy.uint8)
            x, y = ((width - ink.shape[1]) // 2 if centered else 1), (
                16 - ink.shape[0]
            ) // 2
            result[y : y + ink.shape[0], x : x + ink.shape[1]] = (
                ink.astype(numpy.uint16) * 15 + 127
            ) // 255
            return result
    raise ValueError(
        "Resident UI text exceeds the sprite dimensions: {}".format(text)
    )


def plan_resident_text(with_variants=False):
    from tools.src.union.indexed_texture import swizzle, unswizzle

    translations = catalog()
    original = Path("0_original/DATA/pr.bin").read_bytes()
    packed = numpy.frombuffer(unswizzle(original[:0x10000], 256, 256), numpy.uint8)
    pixels = numpy.stack([packed & 15, packed >> 4], axis=1).reshape(256, 512)
    result = pixels.copy()
    if pixels[:16, 404:].any() or pixels[240:].any():
        raise ValueError("Reserved resident UI atlas space is occupied")
    if pixels[32:48, 428:].any():
        raise ValueError("Reserved return-confirmation atlas space is occupied")
    if pixels[192:208, 422:512].any():
        raise ValueError("Reserved selection-confirmation atlas space is occupied")
    menu = [
        ("sys_menu_save", 0, 46),
        ("sys_menu_load", 48, 46),
        ("sys_menu_options", 96, 74),
        ("sys_menu_screenshot", 170, 126),
        ("sys_menu_title", 296, 108),
        ("sys_menu_extras", 404, 108),
    ]
    for key, left, width in menu:
        result[:16, left : left + width] = render_cell(translations[key], width)
    result[48:64, 168:396] = render_cell(translations["ui_skip_prologue"], 228)
    result[16:32, :48] = render_cell(translations["ui_skip_yes"], 48)
    result[16:32, 48:96] = render_cell(translations["ui_skip_no"], 48)
    result[32:48, 296:420] = render_cell(translations["ui_return_title"], 124)
    result[32:48, 428:512] = render_cell(translations["ui_return_extras"], 84)
    result[144:160, :224] = render_cell(translations["ui_no_load_data"], 224)
    unsaved = translations["ui_unsaved_data"].splitlines()
    if len(unsaved) != 2:
        raise ValueError("Unsaved-data warning must contain two lines")
    result[144:160, 224:424] = render_cell(unsaved[0], 200, centered=False)
    result[224:240, 224:304] = render_cell(unsaved[1], 80, centered=False)
    result[192:208, 422:512] = render_cell(translations["ui_confirm_selection"], 90)
    lines = translations["ui_storage_check"].splitlines()
    if len(lines) != 3:
        raise ValueError("Storage warning must contain three translated lines")
    for font_width in range(14 * 64, 9 * 64 - 1, -8):
        runs = [glyph_run(text, font_width) for text in lines]
        if sum(ink.shape[1] + 2 for ink in runs) <= 512 and all(
            ink.shape[1] <= 238 and ink.shape[0] <= 14 for ink in runs
        ):
            break
    else:
        raise ValueError(
            "Storage warning exceeds its frame dimensions"
        )
    source_x = 0
    quads = []
    for ink, screen_y in zip(runs, [109, 131, 147]):
        width = ink.shape[1] + 2
        top = 240 + (16 - ink.shape[0]) // 2
        result[top : top + ink.shape[0], source_x + 1 : source_x + width - 1] = (
            ink.astype(numpy.uint16) * 15 + 127
        ) // 255
        quads.append((source_x, width, (480 - width) // 2, screen_y))
        source_x += width
    variants = {6: quads}
    for state, key, (u, v, capacity) in [
        (7, "ui_storage_loading", (438, 80, 74)),
        (11, "ui_storage_saving", (446, 96, 66)),
    ]:
        # These tails are blank and lie outside every native resident sprite.
        if pixels[v : v + 16, u : u + capacity].any():
            raise ValueError("Reserved storage heading cell is occupied")
        ink = glyph_run(translations[key], font_width)
        if ink.shape[1] > capacity - 2 or ink.shape[0] > 14:
            raise ValueError("Storage heading exceeds its glyph cell")
        width = ink.shape[1] + 2
        top = v + (16 - ink.shape[0]) // 2
        result[top : top + ink.shape[0], u + 1 : u + width - 1] = (
            ink.astype(numpy.uint16) * 15 + 127
        ) // 255
        variants[state] = [(u, width, (480 - width) // 2, 109)] + quads[1:]
    raw = result.reshape(-1)
    encoded = (raw[::2] | raw[1::2] << 4).astype(numpy.uint8).tobytes()
    return swizzle(encoded, 256, 256), variants if with_variants else quads


def generate_resident_ui_data():
    pixels, variants = plan_resident_text(with_variants=True)
    text = ".autoregion\n.align 4\n"
    for state, label in [
        (6, "ui_warning_quads"),
        (7, "ui_loading_warning_quads"),
        (11, "ui_saving_warning_quads"),
    ]:
        text += label + ":\n"
        text += "".join(".dh {},{},{},{}\n".format(*quad) for quad in variants[state])
    text += ".endautoregion\n"
    Path("tools/src/eboot/resident_ui_data.inc").write_text(text, encoding="utf-8")


def patch_resident_ui(path="3_patched/DATA/pr.bin"):
    resident = bytearray(Path(path).read_bytes())
    # Keep resource 6 byte-for-byte original: pagination belongs in the script.
    resident[:0x10000] = plan_resident_text()[0]
    Path(path).write_bytes(resident)
