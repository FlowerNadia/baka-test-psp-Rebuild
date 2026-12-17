"""Workbook-driven lap-completion captions for the original animated slices."""

import json
from pathlib import Path

import freetype
import numpy as np
from PIL import Image

from tools.src.text import FONT_PATH, catalog
from tools.src.union.indexed_texture import quantize, round_outline, swizzle, unswizzle

SLICE_WIDTH = 54
SLICE_STEP = 56
ORIGIN = (54, 166)
VARIANTS = [(278, 166), (408, 400)]


def word_mask(text, width, center=False):
    face = freetype.Face(FONT_PATH)
    face.set_char_size(23 * 64, 32 * 64)
    glyphs = []
    pen = 0
    left = 0
    right = 0
    for character in text:
        if not face.get_char_index(character):
            raise ValueError("Lap banner font lacks " + repr(character))
        face.load_char(character)
        b = face.glyph.bitmap
        pixels = np.asarray(b.buffer, np.uint8).reshape(b.rows, abs(b.pitch))[
            :, : b.width
        ]
        if b.pitch < 0:
            pixels = pixels[::-1]
        x = pen + face.glyph.bitmap_left
        y = 35 - face.glyph.bitmap_top
        glyphs.append((x, y, pixels))
        left = min(left, x)
        right = max(right, x + b.width)
        pen += face.glyph.advance.x >> 6
    length = max(pen, right) - left
    if length + 10 > width:
        raise ValueError("Lap caption exceeds its text area: " + text)
    origin = ((width - length) // 2 if center else 5) - left
    out = np.zeros((54, width), np.uint8)
    for x, y, pixels in glyphs:
        if not pixels.size:
            continue
        x += origin
        h, w = pixels.shape
        if x < 4 or x + w > width - 4 or y < 4 or y + h > 50:
            raise ValueError("Lap glyph exceeds its outline margin")
        np.maximum(out[y : y + h, x : x + w], pixels, out=out[y : y + h, x : x + w])
    return out


def caption_art(prefix, suffix):
    mask = np.zeros((54, 216), np.uint8)
    mask[:, :74] = word_mask(prefix, 74, center=True)
    mask[:, 74:] = word_mask(suffix, 142)

    outline = round_outline(mask, 4)
    shadow_alpha = np.zeros_like(mask)
    shadow_alpha[2:, 1:] = np.rint(outline[:-2, :-1] * 0.7)
    shadow = Image.new("RGBA", (216, 54), (45, 40, 50, 0))
    shadow.putalpha(Image.fromarray(shadow_alpha))
    outer = Image.new("RGBA", (216, 54), (85, 62, 76, 0))
    outer.putalpha(Image.fromarray(outline))
    white = Image.new("RGBA", (216, 54), "white")
    white.putalpha(Image.fromarray(round_outline(mask, 3)))
    rgba = np.empty((54, 216, 4), np.uint8)
    for y in range(54):
        t = np.clip((y - 8) / 35, 0, 1)
        rgba[y, :, :3] = np.rint(
            np.array([255, 148, 190]) * (1 - t) + np.array([219, 19, 102]) * t
        )
    rgba[:, :, 3] = mask
    result = np.asarray(
        Image.alpha_composite(
            Image.alpha_composite(Image.alpha_composite(shadow, outer), white),
            Image.fromarray(rgba),
        )
    )
    if (
        result[0, :, 3].any()
        or result[-1, :, 3].any()
        or result[:, 0, 3].any()
        or result[:, -1, 3].any()
    ):
        raise ValueError("Lap caption touches its sampling boundary")
    return result


def lap_art(palette, text=None):
    text = catalog() if text is None else text
    phrases = [text["board_lap_complete_one"], text["board_lap_complete_many"]]
    words = []
    for phrase in phrases:
        if (
            not isinstance(phrase, str)
            or "\n" in phrase
            or len(phrase.split(" ", 1)) != 2
        ):
            raise ValueError("Lap caption requires a prefix and a shared suffix")
        words.append(phrase.split(" ", 1))
    if words[0][1] != words[1][1]:
        raise ValueError(
            "Lap variants need a shared suffix for the native four-slice layout"
        )
    output = []
    for prefix, suffix in words:
        rgba = caption_art(prefix, suffix)
        indices = quantize(rgba, palette)
        indices[rgba[:, :, 3] == 0] = 0
        output.append(indices)
    if not np.array_equal(output[0][:, 108:], output[1][:, 108:]):
        raise ValueError("Plural wording exceeds its two variant slices")
    return phrases, output


def compile_lap_banner(pixels, palette, preview=None):
    if len(pixels) != 512 * 512 or len(palette) != 1024:
        raise ValueError("Unsupported lap notification atlas")
    phrases, art = lap_art(palette)
    result = (
        np.frombuffer(unswizzle(pixels, 512, 512), np.uint8).reshape(512, 512).copy()
    )
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    for x, y in VARIANTS:
        if colors[result[y - 1 : y + 55, x - 1 : x + 55], 3].any():
            raise ValueError("Reserved lap variant cell is occupied")
    x, y = ORIGIN
    for i in range(4):
        result[y : y + 54, x + i * 56 : x + i * 56 + 54] = art[0][
            :, i * 54 : (i + 1) * 54
        ]
        result[y : y + 54, x + i * 56 + 54 : x + i * 56 + 56] = 0
    for i, (vx, vy) in enumerate(VARIANTS):
        result[vy : vy + 54, vx : vx + 54] = art[1][:, i * 54 : (i + 1) * 54]
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        for name, image in zip(["one", "many"], art):
            Image.fromarray(colors[image]).save(folder / ("lap-" + name + ".png"))
        (folder / "captions.json").write_text(
            json.dumps(
                dict(
                    phrases=phrases,
                    source_origin=ORIGIN,
                    slice_width=54,
                    slice_step=56,
                    plural_cells=VARIANTS,
                ),
                indent=2,
            )
            + "\n"
        )
    return swizzle(result.tobytes(), 512, 512)
