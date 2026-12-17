import freetype
import numpy
import pandas
from PIL import Image, ImageDraw, ImageFont

from tools.src.text import (
    FONT_PATH,
    catalog,
    convertStringtoBakaImage,
    read_eboot_translations,
)
from tools.src.union.board_banners import (
    compile_checkpoint_banner,
    compile_event_notices,
    compile_instant_card_banner,
    compile_match_end_banner,
    compile_recovery_banner,
)
from tools.src.union.board_labels import compile_move_units
from tools.src.union.board_menu import compile_board_menu
from tools.src.union.hud_status import compile_hud_status
from tools.src.union.indexed_texture import require_gutter, swizzle, unswizzle
from tools.src.union.lap_banner import compile_lap_banner
from tools.src.union.minimap_labels import compile_minimap_labels
from tools.src.union.results_graphics import compile_results

TILE_WIDTH = 110
TILE_HEIGHT = 14
RANK_ORIGIN = (320, 336)
RANK_STRIDE = 32
RANK_WIDTH = 28
RANK_HEIGHT = 14


def isolate_start_prompt(pixels, palette):
    """Render the editable title caption in its isolated native sprite cell."""
    source = numpy.frombuffer(unswizzle(pixels, 512, 160), numpy.uint8).reshape(
        160, 512
    )
    result = source.copy()
    # Sprite 0 originally shares V96 with the final pixels of Free Play's y.
    # A reserved cell, including a clear sampling gutter, avoids that overlap.
    if source[127:149, 203:353].any():
        raise ValueError("Reserved START prompt cell is occupied")
    text = catalog()["title_start_prompt"]
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Title Start prompt must be one nonempty line")
    face = freetype.Face(FONT_PATH)
    if any(not face.get_char_index(c) for c in text):
        raise ValueError("Title prompt font is missing a glyph")
    font = ImageFont.truetype(FONT_PATH, 14)
    left, top, right, bottom = font.getbbox(text)
    if right - left > 144 or bottom - top > 16:
        raise ValueError("Title Start prompt exceeds 144x16px")
    mask = Image.new("L", (148, 20))
    ImageDraw.Draw(mask).text(
        ((148 - (right - left)) // 2 - left, (20 - (bottom - top)) // 2 - top),
        text,
        font=font,
        fill=255,
    )
    coverage = numpy.asarray(mask)
    require_gutter(coverage, "Title prompt touches its sampling gutter")
    colors = numpy.frombuffer(palette, numpy.uint8).reshape(256, 4)
    # Reuse only the original caption's near-white alpha ramp. Index 255 is
    # blue in this atlas, so writing a generic white index corrupts the art.
    indices = numpy.unique(source[97:116, 204:352])
    indices = indices[
        (colors[indices, :3].min(axis=1) >= 250) & (colors[indices, 3] > 0)
    ]
    if (
        not len(indices)
        or not numpy.any(colors[indices, 3] == 255)
        or colors[0, 3] != 0
    ):
        raise ValueError("Original title caption palette ramp changed")
    lut = indices[
        numpy.abs(numpy.arange(256)[:, None] - colors[indices, 3].astype(int)).argmin(
            axis=1
        )
    ]
    cell = lut[coverage]
    cell[coverage == 0] = 0
    result[128:148, 204:352] = cell
    return swizzle(result.tobytes(), 512, 160)


def load_board_text(workbook="scripts/Baka__Test_Portable_Eboot_text.xlsx"):
    entries = read_eboot_translations(
        pandas.read_excel(workbook, sheet_name="ebootStrs", usecols="A:B"), 279
    )
    labels = []
    for index in range(80, 90):
        if len(entries[index]) != 1:
            raise ValueError("Tile label {} must be one line".format(index))
        labels.append(entries[index][0])
    catalog = pandas.read_excel(workbook, sheet_name="UI additions", usecols="A:C")
    translations = {
        row[0]: row[2] for row in catalog.itertuples(index=False, name=None)
    }
    ordinals = [translations["hud_rank_{}".format(rank)] for rank in range(1, 5)]
    if any(not isinstance(text, str) or not text.strip() for text in ordinals):
        raise ValueError("HUD ordinal translations are incomplete")
    face = freetype.Face(FONT_PATH)
    for text in labels + ordinals:
        if any(not face.get_char_index(character) for character in text):
            raise ValueError("Board font lacks a glyph in: {}".format(text))
    return labels, ordinals


def fit_font(texts, width, height, stroke):
    for size in range(11, 8, -1):
        font = ImageFont.truetype(FONT_PATH, size)
        boxes = [font.getbbox(text, stroke_width=stroke) for text in texts]
        if all(
            right - left <= width - 2 and bottom - top <= height - 2
            for left, top, right, bottom in boxes
        ):
            return font
    raise ValueError(
        "Board text cannot fit without changing its wording: {}".format(texts)
    )


def text_masks(text, font, width, height, stroke):
    left, top, right, bottom = font.getbbox(text, stroke_width=stroke)
    if right - left > width - 2 or bottom - top > height - 2:
        raise ValueError("Board text exceeds its sprite rectangle: {}".format(text))
    origin = ((width - right + left) // 2 - left, (height - bottom + top) // 2 - top)
    fill = Image.new("L", (width, height))
    outline = Image.new("L", (width, height))
    ImageDraw.Draw(fill).text(origin, text, font=font, fill=255)
    ImageDraw.Draw(outline).text(
        origin, text, font=font, fill=255, stroke_width=stroke, stroke_fill=255
    )
    for mask in [fill, outline]:
        values = numpy.asarray(mask)
        require_gutter(
            values, "Board text touches a sampling boundary: {}".format(text)
        )
    return numpy.asarray(fill), numpy.asarray(outline)


def indexed_outline(fill, outline, palette):
    colors = (
        numpy.frombuffer(palette, dtype=numpy.uint8)
        .reshape((-1, 4))
        .astype(numpy.int64)
    )
    colors[:, :3] *= colors[:, 3:4]
    colors[:, 3] *= 255
    target = numpy.stack([fill, fill, fill, outline], axis=-1).astype(numpy.int64) * 255
    distance = ((target[:, :, None, :] - colors[None, None, :, :]) ** 2).sum(axis=-1)
    result = distance.argmin(axis=-1).astype(numpy.uint8)
    result[outline == 0] = 0
    return result


def compile_tile_labels(pixels, width, height, palette, labels):
    if (width, height) != (256, 72) or len(palette) != 1024 or len(labels) != 10:
        raise ValueError("Unsupported tile-name atlas layout")
    font = fit_font(labels, TILE_WIDTH, TILE_HEIGHT, 1)
    original = numpy.frombuffer(
        unswizzle(pixels, width, height), dtype=numpy.uint8
    ).reshape((height, width))
    if original[:, TILE_WIDTH * 2 :].any() or original[TILE_HEIGHT * 5 :].any():
        raise ValueError("Unexpected artwork outside the tile-name cells")
    result = numpy.zeros((height, width), dtype=numpy.uint8)
    for index, text in enumerate(labels):
        fill, outline = text_masks(text, font, TILE_WIDTH, TILE_HEIGHT, 1)
        tile = indexed_outline(fill, outline, palette)
        left = index % 2 * TILE_WIDTH
        top = index // 2 * TILE_HEIGHT
        result[top : top + TILE_HEIGHT, left : left + TILE_WIDTH] = tile
    return swizzle(result.tobytes(), width, height)


def compile_hud_ordinals(pixels, width, height, ordinals):
    if (width, height) != (512, 352) or len(ordinals) != 4:
        raise ValueError("Unsupported board HUD atlas layout")
    result = (
        numpy.frombuffer(unswizzle(pixels, width, height), dtype=numpy.uint8)
        .reshape((height, width))
        .copy()
    )
    origin_x, origin_y = RANK_ORIGIN
    if result[origin_y : origin_y + 16, origin_x : origin_x + RANK_STRIDE * 4].any():
        raise ValueError("Reserved HUD ordinal strip is already occupied")
    font = fit_font(ordinals, RANK_WIDTH, RANK_HEIGHT, 0)
    for panel in range(4):
        left = panel * 72
        for row in range(184, 196):
            result[row, left + 52 : left + 66] = result[row, left + 50]
    for index, text in enumerate(ordinals):
        fill, outline = text_masks(text, font, RANK_WIDTH, RANK_HEIGHT, 0)
        left = origin_x + index * RANK_STRIDE
        result[origin_y : origin_y + RANK_HEIGHT, left : left + RANK_WIDTH] = (
            numpy.where(fill >= 128, 255, 0)
        )
    return swizzle(result.tobytes(), width, height)


def load_card_banner(workbook="scripts/Baka__Test_Portable_Eboot_text.xlsx"):
    catalog = pandas.read_excel(workbook, sheet_name="UI additions", usecols="A:C")
    matches = [
        row[2]
        for row in catalog.itertuples(index=False, name=None)
        if row[0] == "board_card_get"
    ]
    if len(matches) != 1 or not isinstance(matches[0], str) or not matches[0].strip():
        raise ValueError("Missing card acquisition caption")
    return matches[0]


def compile_card_banner(pixels, width, height, palette, text):
    if (width, height) != (512, 512) or len(palette) != 1024:
        raise ValueError("Unsupported animated card banner atlas")
    face = freetype.Face(FONT_PATH)
    if any(not face.get_char_index(character) for character in text):
        raise ValueError("Card banner font lacks a glyph")
    font = None
    for size in range(30, 17, -1):
        candidate = ImageFont.truetype(FONT_PATH, size)
        left, top, right, bottom = candidate.getbbox(text, stroke_width=3)
        if right - left <= 194 and bottom - top <= 36:
            font = candidate
            break
    if font is None:
        raise ValueError("Card acquisition caption exceeds the banner")
    origin = ((196 - right + left) // 2 - left, (38 - bottom + top) // 2 - top)
    artwork = Image.new("RGBA", (196, 38))
    draw = ImageDraw.Draw(artwork)
    draw.text(
        origin, text, font=font, fill="black", stroke_width=3, stroke_fill="black"
    )
    draw.text(
        origin, text, font=font, fill="white", stroke_width=2, stroke_fill="white"
    )
    draw.text(
        origin,
        text,
        font=font,
        fill=(255, 237, 50, 255),
        stroke_width=1,
        stroke_fill="black",
    )
    colors = numpy.frombuffer(palette, numpy.uint8).reshape(256, 4).astype(numpy.int64)
    colors[:, :3] *= colors[:, 3:4]
    colors[:, 3] *= 255
    rgba = numpy.asarray(artwork).astype(numpy.int64)
    rgba[:, :, :3] *= rgba[:, :, 3:4]
    rgba[:, :, 3] *= 255
    indices = (
        ((rgba[:, :, None, :] - colors[None, None, :, :]) ** 2)
        .sum(axis=-1)
        .argmin(axis=-1)
        .astype(numpy.uint8)
    )
    indices[numpy.asarray(artwork)[:, :, 3] == 0] = 0
    require_gutter(indices, "Card banner touches a sampling boundary")
    result = (
        numpy.frombuffer(unswizzle(pixels, width, height), numpy.uint8)
        .reshape(height, width)
        .copy()
    )
    # Seven original animated slices, source stride 40, destination stride 28.
    # Each slice contributes exactly 28 pixels of the complete English banner.
    result[306:344, 228:508] = 0
    for index in range(7):
        left = 228 + index * 40
        result[306:344, left : left + 28] = indices[:, index * 28 : (index + 1) * 28]
    return swizzle(result.tobytes(), width, height)


def compile_profile_subject(pixels, palette, text):
    if len(palette) != 1024 or len(pixels) != 256 * 480:
        raise ValueError("Unsupported character-profile atlas")
    result = (
        numpy.frombuffer(unswizzle(pixels, 256, 480), numpy.uint8)
        .reshape(480, 256)
        .copy()
    )
    if result[448:464, 64:132].any():
        raise ValueError("Reserved full subject-heading cell is occupied")
    # Same 11px lettering as the subject value, measured into a compact label.
    # The profile band is 16px high.
    glyphs = numpy.zeros((14, 64), dtype=numpy.uint8)
    convertStringtoBakaImage(text, (0, 0), (64, 14), glyphs, isTitleStr=True)
    # Center the visible lettering, rather than letting the thin descenders
    # push its main body toward the top. Keep placement on whole native pixels.
    weights = glyphs.sum(axis=1)
    if not weights.sum():
        raise ValueError("Character-profile heading has no visible lettering")
    ink_top, ink_bottom = numpy.flatnonzero(weights)[[0, -1]]
    center = numpy.dot(numpy.arange(14), weights) / weights.sum()
    top = int(numpy.floor(7.5 - center + 0.5))
    top = max(1 - int(ink_top), min(top, 14 - int(ink_bottom)))
    mask = numpy.zeros((16, 64), dtype=numpy.uint8)
    mask[top : top + int(ink_bottom) + 1] = glyphs[: int(ink_bottom) + 1]
    colors = numpy.frombuffer(palette, numpy.uint8).reshape(256, 4)
    rgba = numpy.tile(colors[43], (16, 68, 1)).astype(numpy.int64)
    rgba[[0, -1], :] = colors[34]
    rgba[:, [0, -1]] = colors[34]
    alpha = mask.astype(float)[:, :, None] / 255
    rgba[:, 2:66] = numpy.rint(
        rgba[:, 2:66] * (1 - alpha) + numpy.array([255] * 4) * alpha
    )
    distance = (
        (rgba[:, :, None, :] - colors[None, None, :, :].astype(numpy.int64)) ** 2
    ).sum(axis=-1)
    result[448:464, 64:132] = distance.argmin(axis=-1).astype(numpy.uint8)
    return swizzle(result.tobytes(), 256, 480)


def compile_hud(pixels, palettes, ordinals):
    pixels = compile_hud_ordinals(pixels, 512, 352, ordinals)
    for compile_text, preview in [
        (compile_minimap_labels, "4_build/minimap"),
        (compile_board_menu, "4_build/board-menu"),
        (compile_move_units, "4_build/board-labels"),
        (compile_results, "4_build/results"),
        (compile_hud_status, "4_build/hud-status"),
    ]:
        pixels = compile_text(pixels, palettes, preview=preview)
    return pixels


def compile_banners(pixels, palette, card_banner):
    pixels = compile_card_banner(pixels, 512, 512, palette, card_banner)
    for compile_text, preview in [
        (compile_checkpoint_banner, "4_build/board-labels"),
        (compile_recovery_banner, "4_build/board-labels"),
        (compile_lap_banner, "4_build/lap-banner"),
        (compile_match_end_banner, "4_build/match-end"),
        (compile_instant_card_banner, "4_build/instant-card"),
    ]:
        pixels = compile_text(pixels, palette, preview=preview)
    return compile_event_notices(
        pixels, palette, 1160, preview="3_patched/previews/remaining-ui"
    )
