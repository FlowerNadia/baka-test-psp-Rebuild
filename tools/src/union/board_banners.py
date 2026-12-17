"""Board and battle event captions in their native indexed atlas cells."""

import json
import os
from pathlib import Path

import freetype
import numpy as np
from PIL import Image, ImageDraw, ImageFont

from tools.src.text import FONT_PATH, catalog
from tools.src.union.indexed_texture import (
    quantize,
    require_gutter,
    round_outline,
    swizzle,
    unswizzle,
)
from tools.src.union.latin_raster import LatinRasterFont

EVENT_FONT = os.path.join(
    os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALNB.TTF"
)
CHECKPOINT_RECT = (208, 254, 204, 24)  # Native sprite 280, unchanged geometry.
RECOVERY_RECT = (0, 404, 208, 52)
RECOVERY_SLICE_WIDTH = 52
RECOVERY_SCREEN_STEP = 46
INSTANT_CARD_KEY = "board_instant_activation_card"
INSTANT_CARD_RECT = (
    348,
    346,
    156,
    28,
)  # Native sprite 290; burst is separate sprite 291.
MATCH_END_KEY = "board_match_end"
MATCH_END_RECT = (184, 58, 232, 56)  # Sprite 274, drawn by overlay kind 4.
MATCH_END_FONT_SIZE = 27


def _caption(text, palette, dimensions, sizes, padding, layers):
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Banner caption must be one nonempty line")
    face = freetype.Face(FONT_PATH)
    if any(not face.get_char_index(c) for c in text):
        raise ValueError("Banner font lacks a character: " + text)
    width, height = dimensions
    stroke = max(layer[1] for layer in layers)
    for size in sizes:
        font = ImageFont.truetype(FONT_PATH, size)
        left, top, right, bottom = font.getbbox(text, stroke_width=stroke)
        if right - left <= width - padding[0] and bottom - top <= height - padding[1]:
            break
    else:
        raise ValueError("Banner caption exceeds its atlas cell: " + text)
    image = Image.new("RGBA", dimensions)
    draw = ImageDraw.Draw(image)
    origin = (
        (width - (right - left)) // 2 - left,
        (height - (bottom - top)) // 2 - top,
    )
    for fill, stroke, outline in layers:
        draw.text(
            origin, text, font=font, fill=fill, stroke_width=stroke, stroke_fill=outline
        )
    rgba = np.asarray(image)
    indices = quantize(rgba, palette)
    indices[rgba[:, :, 3] == 0] = 0
    require_gutter(indices, "Banner caption touches its sampling gutter: " + text)
    return indices, size


def compile_checkpoint_banner(pixels, palette, preview=None):
    if len(pixels) != 512 * 512 or len(palette) != 1024:
        raise ValueError("Unsupported checkpoint notification atlas")
    text = catalog()["board_checkpoint_passed"]
    if not isinstance(text, str) or not text.strip():
        raise ValueError("Checkpoint translation is missing or empty")
    x, y, w, h = CHECKPOINT_RECT
    indices, _ = _caption(
        text,
        palette,
        (w, h),
        range(20, 11, -1),
        (4, 4),
        [("white", 1, (70, 70, 70, 255))],
    )
    result = (
        np.frombuffer(unswizzle(pixels, 512, 512), np.uint8).reshape(512, 512).copy()
    )
    result[y : y + h, x : x + w] = indices
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
        Image.fromarray(colors[indices], "RGBA").save(folder / "checkpoint-passed.png")
    return swizzle(result.tobytes(), 512, 512)


def recovery_art(palette):
    pixels, _ = _caption(
        catalog()["board_recovery_exam"],
        palette,
        (4 * RECOVERY_SCREEN_STEP, RECOVERY_RECT[3]),
        range(28, 17, -1),
        (4, 4),
        [
            ((25, 31, 42), 4, (15, 30, 49)),
            ((25, 31, 42), 3, (41, 148, 211)),
            ((25, 31, 42), 1, "white"),
        ],
    )
    return pixels


def compile_recovery_banner(pixels, palette, preview=None):
    if len(pixels) != 512 * 512 or len(palette) != 1024:
        raise ValueError("Unsupported native board banner atlas")
    indices = recovery_art(palette)
    result = (
        np.frombuffer(unswizzle(pixels, 512, 512), np.uint8).reshape(512, 512).copy()
    )
    x, y, w, h = RECOVERY_RECT
    result[y : y + h, x : x + w] = 0
    # Native quads are 52px wide but advance only 46px. Clear their final six
    # columns so adjacent slices join without double-blending antialiased ink.
    for i in range(4):
        result[
            y : y + h,
            i * RECOVERY_SLICE_WIDTH : i * RECOVERY_SLICE_WIDTH + RECOVERY_SCREEN_STEP,
        ] = indices[:, i * RECOVERY_SCREEN_STEP : (i + 1) * RECOVERY_SCREEN_STEP]
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
        Image.fromarray(colors[indices], "RGBA").save(folder / "recovery-exam.png")
    return swizzle(result.tobytes(), 512, 512)


def instant_card_art(palette, text):
    return _caption(
        text,
        palette,
        INSTANT_CARD_RECT[2:],
        range(18, 11, -1),
        (8, 6),
        [((255, 247, 132, 255), 1, (92, 77, 30, 255))],
    )


def compile_instant_card_banner(pixels, palette, preview=None):
    if len(pixels) != 512 * 512 or len(palette) != 1024:
        raise ValueError("Unsupported native instant-activation atlas")
    text = catalog().get(INSTANT_CARD_KEY)
    indices, size = instant_card_art(palette, text)
    result = (
        np.frombuffer(unswizzle(pixels, 512, 512), np.uint8).reshape(512, 512).copy()
    )
    x, y, width, height = INSTANT_CARD_RECT
    result[y : y + height, x : x + width] = indices
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
        Image.fromarray(colors[indices], "RGBA").save(
            folder / "instant-activation-card.png"
        )
        (folder / "instant-activation-card.json").write_text(
            json.dumps(
                dict(
                    key=INSTANT_CARD_KEY,
                    text=text,
                    sprite=290,
                    source_rect=INSTANT_CARD_RECT,
                    font_size=size,
                    native_screen_position=[162, 206],
                    native_burst_sprite=291,
                ),
                ensure_ascii=False,
                indent=2,
            )
            + "\n",
            encoding="utf-8",
        )
    return swizzle(result.tobytes(), 512, 512)


def match_end_art(palette, text):
    if not isinstance(text, str) or not text.strip() or "\n" in text or "\r" in text:
        raise ValueError(
            "Match-end banner must be a nonempty single line"
        )
    width, height = MATCH_END_RECT[2:]
    face = LatinRasterFont(FONT_PATH, MATCH_END_FONT_SIZE)
    left, top, right, bottom = face.getbbox(text)
    if right - left > width - 12 or bottom - top > height - 12:
        raise ValueError(
            "Match-end banner exceeds its native layout: " + text
        )
    image = Image.new("L", (width, height))
    face.paint(
        image,
        text,
        (width - (right - left)) // 2 - left,
        (height - (bottom - top)) // 2 - top,
    )
    mask = np.asarray(image)
    art = Image.new("RGBA", (width, height))
    for radius, color in [(4, (32, 32, 32)), (3, (255, 255, 255)), (1, (24, 24, 24))]:
        layer = Image.new("RGBA", (width, height), (*color, 0))
        layer.putalpha(Image.fromarray(round_outline(mask, radius)))
        art = Image.alpha_composite(art, layer)
    # Neutral gray bevel-like fill, matching the original monochrome callout.
    yy = np.flatnonzero(mask.any(axis=1))
    gradient = np.clip(
        235 - (np.arange(height) - yy.min()) * 90 / max(1, int(yy.max() - yy.min())),
        145,
        235,
    ).astype(np.uint8)
    rgba = np.empty((height, width, 4), np.uint8)
    rgba[:, :, :3] = gradient[:, None, None]
    rgba[:, :, 3] = mask
    art = np.asarray(Image.alpha_composite(art, Image.fromarray(rgba)))
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    choices = np.flatnonzero(
        (colors[:, 0] == colors[:, 1]) & (colors[:, 1] == colors[:, 2])
    )
    indices = quantize(art, palette, choices)
    indices[art[:, :, 3] == 0] = 0
    require_gutter(indices, "Match-end outline crosses its transparent sampling gutter")
    return indices


def compile_match_end_banner(pixels, palette, preview=None):
    if len(pixels) != 512 * 512 or len(palette) != 1024:
        raise ValueError("Unsupported match-ending notification atlas")
    text = catalog()[MATCH_END_KEY]
    indices = match_end_art(palette, text)
    result = (
        np.frombuffer(unswizzle(pixels, 512, 512), np.uint8).reshape(512, 512).copy()
    )
    x, y, width, height = MATCH_END_RECT
    result[y : y + height, x : x + width] = indices
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
        Image.fromarray(colors[indices]).save(folder / "match-end.png")
        (folder / "layout.json").write_text(
            json.dumps(
                dict(
                    key=MATCH_END_KEY,
                    text=text,
                    sprite=274,
                    rect=MATCH_END_RECT,
                    font_size=MATCH_END_FONT_SIZE,
                    native_animation="original zoom/shake/fade",
                ),
                indent=2,
            )
            + "\n",
            encoding="utf-8",
        )
    return swizzle(result.tobytes(), 512, 512)


def event_art(text, width, height, size, palette, blue=True):
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Notification translation is missing or empty")
    face = LatinRasterFont(EVENT_FONT, size)
    left, top, right, bottom = face.getbbox(text)
    if right - left > width - 6 or bottom - top > height - 6:
        raise ValueError("Notification exceeds its native cell: " + text)
    mask = Image.new("L", (width, height))
    face.paint(
        mask,
        text,
        (width - (right - left)) // 2 - left,
        (height - (bottom - top)) // 2 - top,
    )
    coverage = np.asarray(mask)
    image = Image.new("RGBA", mask.size)
    for radius, color in [
        (2, (30, 65, 105) if blue else (40, 40, 40)),
        (1, (255, 255, 255)),
        (0, (212, 230, 255) if blue else (255, 255, 255)),
    ]:
        layer = Image.new("RGBA", mask.size, (*color, 0))
        layer.putalpha(Image.fromarray(round_outline(coverage, radius)))
        image = Image.alpha_composite(image, layer)
    rgba = np.asarray(image)
    indexed = quantize(rgba, palette)
    indexed[rgba[:, :, 3] == 0] = 0
    require_gutter(indexed, "Notification touches its native sampling gutter: " + text)
    return indexed


def compile_event_notices(pixels, palette, resource, preview=None):
    width, height = (512, 512) if resource == 1160 else (256, 368)
    if len(pixels) != width * height:
        raise ValueError("Unexpected notification atlas dimensions")
    source = np.frombuffer(unswizzle(pixels, width, height), np.uint8).reshape(
        height, width
    )
    result = source.copy()
    text, report = catalog(), []

    def put(key, rect, size, blue=True):
        x, y, w, h = rect
        result[y : y + h, x : x + w] = event_art(text[key], w, h, size, palette, blue)
        report.append(dict(key=key, text=text[key], rect=rect, font_size=size))

    if resource == 1160:
        words = text["board_skip_turn"].split()
        if len(words) != 4:
            raise ValueError(
                "Turn-skip wave requires four translated words"
            )
        # Native four-piece wave: 48px pieces with a 50px source/draw stride.
        for i, word in enumerate(words):
            result[116:164, 184 + i * 50 : 232 + i * 50] = event_art(
                word, 48, 48, 18, palette
            )
        report.append(
            dict(
                key="board_skip_turn",
                text=text["board_skip_turn"],
                words=words,
                source_stride=50,
                native_sprite=282,
            )
        )
        put("board_area_monopoly", (0, 280, 196, 24), 17, False)
        put("board_area_monopoly_broken", (196, 280, 216, 24), 17, False)
        put("board_war_begin", (0, 306, 228, 38), 21)
    else:
        put("battle_evaded", (132, 132, 52, 28), 13)
        whole = event_art(text["battle_stop"], 160, 32, 20, palette)
        for i in range(5):
            result[336:368, i * 34 : i * 34 + 32] = whole[:, i * 32 : i * 32 + 32]
        report.append(
            dict(
                key="battle_stop",
                text=text["battle_stop"],
                pieces=5,
                source_stride=34,
                piece_width=32,
            )
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
        Image.fromarray(colors[result]).save(folder / ("notices-%d.png" % resource))
        (folder / ("notices-%d.json" % resource)).write_text(
            json.dumps(report, indent=2) + "\n"
        )
    return swizzle(result.astype(np.uint8).tobytes(), width, height)
