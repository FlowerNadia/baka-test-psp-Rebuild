"""Latin bitmap text with consistent grid fitting and an explicit baseline.

Rodin's embedded CFF hints shift some Latin stems below the baseline at small
sizes. FreeType's light Latin autohinter aligns their stems and x-height as a
cohort using the selected face and size.
"""

from functools import lru_cache

import freetype
import numpy as np
from PIL import Image, ImageChops

LATIN_LOAD_FLAGS = (
    freetype.FT_LOAD_RENDER
    | freetype.FT_LOAD_FORCE_AUTOHINT
    | freetype.FT_LOAD_TARGET_LIGHT
)


class LatinRasterFont:
    def __init__(self, path, size):
        if not isinstance(size, int) or size <= 0:
            raise ValueError("Invalid Latin bitmap font size")
        self.face = freetype.Face(str(path))
        self.face.set_pixel_sizes(0, size)
        self.size = size
        self.ascent = max(
            self.glyph(c)[1]
            for c in "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"
        )

    @lru_cache(maxsize=512)
    def glyph(self, char):
        if (
            len(char) != 1
            or not char.isprintable()
            or not self.face.get_char_index(char)
        ):
            raise ValueError("Latin bitmap font has no printable glyph: " + repr(char))
        self.face.load_char(char, LATIN_LOAD_FLAGS)
        g = self.face.glyph
        b = g.bitmap
        pixels = (
            np.array(b.buffer, np.uint8)
            .reshape(b.rows, abs(b.pitch))[:, : b.width]
            .copy()
        )
        if b.pitch < 0:
            pixels = pixels[::-1].copy()
        if g.advance.x % 64:
            raise ValueError("Latin grid fitting returned a fractional advance")
        return g.bitmap_left, g.bitmap_top, g.advance.x // 64, pixels

    def getbbox(self, text):
        if not isinstance(text, str) or "\n" in text or "\r" in text:
            raise ValueError("Latin bitmap text must be a string without line breaks")
        x = 0
        left = 0
        right = 0
        top = 0
        bottom = 0
        for char in text:
            bearing, ascent, advance, pixels = self.glyph(char)
            if pixels.size:
                left = min(left, x + bearing)
                right = max(right, x + bearing + pixels.shape[1])
                top = min(top, -ascent)
                bottom = max(bottom, pixels.shape[0] - ascent)
            x += advance
        return left, top, max(right, x), bottom

    def paint(self, image, text, x, baseline):
        if image.mode != "L" or not isinstance(x, int) or not isinstance(baseline, int):
            raise ValueError("Latin text needs an integer baseline on a coverage image")
        pen = x
        for char in text:
            bearing, ascent, advance, pixels = self.glyph(char)
            if pixels.size:
                left = pen + bearing
                top = baseline - ascent
                right = left + pixels.shape[1]
                bottom = top + pixels.shape[0]
                if left < 0 or top < 0 or right > image.width or bottom > image.height:
                    raise ValueError(
                        "Latin glyph exceeds the destination bitmap"
                    )
                box = (left, top, right, bottom)
                image.paste(
                    ImageChops.lighter(image.crop(box), Image.fromarray(pixels)), box
                )
            pen += advance
