"""Restore the mandarin-carton artwork from the original atlas."""

import numpy as np

from tools.src.union.indexed_texture import swizzle, unswizzle


def restore_original_mandarin(pixels, palette, original_pixels, original_palette):
    """Copy the carton cell, including its Japanese lettering."""
    if len(pixels) != 512 * 320 or len(original_pixels) != 512 * 320:
        raise ValueError("Unsupported original mandarin-object atlas")
    if len(palette) != 1024 or palette != original_palette:
        raise ValueError(
            "The original mandarin object requires its exact original palette"
        )
    current = (
        np.frombuffer(unswizzle(pixels, 512, 320), np.uint8).reshape(320, 512).copy()
    )
    original = np.frombuffer(unswizzle(original_pixels, 512, 320), np.uint8).reshape(
        320, 512
    )
    current[:58, :72] = original[:58, :72]
    return swizzle(current.tobytes(), 512, 320)
