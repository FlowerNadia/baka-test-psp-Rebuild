"""Compile the exam result labels and grading stamps from the UI workbook."""

from collections import deque
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from tools.src.text import catalog
from tools.src.union.board_labels import SIGN_FONT
from tools.src.union.indexed_texture import quantize, swizzle, unswizzle

# Only these source rectangles belong to this compiler. The points caption
# uses previously empty space; the original decimal-dot sprite is untouched.
RESULT_RECTS = [
    (409, 226, 38, 14),
    (447, 226, 38, 14),
    (448, 336, 44, 16),
    (0, 252, 84, 84),
    (86, 252, 78, 80),
    (166, 252, 78, 80),
]


def lettering(text, width, height, size, color, lines=None):
    font = ImageFont.truetype(SIGN_FONT, size)
    lines = [text] if lines is None else lines
    if " ".join(lines).split() != text.split():
        raise ValueError("Result text must be a nonempty string")
    image = Image.new("RGBA", (width, height))
    draw = ImageDraw.Draw(image)
    step = height // len(lines)
    for row, line in enumerate(lines):
        box = font.getbbox(line)
        w, h = box[2] - box[0], box[3] - box[1]
        if w > width - 2 or h > step:
            raise ValueError("Result text exceeds its text area: " + text)
        draw.text(
            ((width - w) // 2 - box[0], row * step + (step - h) // 2 - box[1]),
            line,
            font=font,
            fill=color,
        )
    return np.asarray(image)


def stamp_ink_mask(cell, palette, bounds, expected_components):
    """Select only detached Japanese strokes, preserving the connected rim."""
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if tuple(colors[255]) != (255, 255, 255, 255):
        raise ValueError("Unsupported grading-stamp paper color")
    rgb = colors[cell, :3].astype(int)
    # Near-white antialias pixels can bridge a letter to the flower rim.
    # Separate the colored strokes first, then reclaim only their fringe.
    near_white = (rgb.min(axis=2) >= 230) & (rgb.max(axis=2) - rgb.min(axis=2) < 5)
    visible = (colors[cell, 3] > 0) & (cell != 255) & ~near_white
    seen = np.zeros(cell.shape, bool)
    selected = np.zeros(cell.shape, bool)
    height, width = cell.shape
    l, t, r, b = bounds
    count = 0
    for y, x in zip(*np.nonzero(visible)):
        if seen[y, x]:
            continue
        seen[y, x] = True
        pending = deque([(y, x)])
        component = []
        while pending:
            cy, cx = pending.popleft()
            component.append((cy, cx))
            for dy in [-1, 0, 1]:
                for dx in [-1, 0, 1]:
                    ny, nx = cy + dy, cx + dx
                    if (
                        0 <= ny < height
                        and 0 <= nx < width
                        and visible[ny, nx]
                        and not seen[ny, nx]
                    ):
                        seen[ny, nx] = True
                        pending.append((ny, nx))
        ys, xs = zip(*component)
        if min(xs) >= l and max(xs) < r and min(ys) >= t and max(ys) < b:
            selected[ys, xs] = True
            count += 1
    if count != expected_components:
        raise ValueError(
            "Grading-stamp source ink no longer matches its isolated strokes"
        )

    def neighbors(mask):
        padded = np.pad(mask, 1)
        result = np.zeros(mask.shape, bool)
        for dy in range(3):
            for dx in range(3):
                result |= padded[dy : dy + height, dx : dx + width]
        return result

    fringe = near_white & (cell != 255) & (colors[cell, 3] > 0)
    selected |= fringe & neighbors(selected) & ~neighbors(visible & ~selected)
    return selected


def compile_results(pixels, palettes, preview=None):
    if len(pixels) != 512 * 352 or len(palettes) != 2:
        raise ValueError("Unsupported exam results atlas")
    result = (
        np.frombuffer(unswizzle(pixels, 512, 352), np.uint8).reshape(352, 512).copy()
    )
    if result[336:352, 448:492].any():
        raise ValueError("Reserved points caption cell is occupied")
    colors = [np.frombuffer(p, np.uint8).reshape(256, 4) for p in palettes]
    text = catalog()
    # Both native CLUTs have dark opaque ink at index 11; keep their native
    # slight color difference rather than replacing or renumbering a palette.
    if any(c[11, 3] != 255 or c[11, :3].max() > 64 for c in colors):
        raise ValueError("Result label ink is incompatible with the HUD palettes")
    for key, x, y, w, h, size in [
        ("results_answered", 409, 226, 38, 14, 9),
        ("results_accuracy", 447, 226, 38, 14, 9),
        ("results_points", 448, 336, 44, 16, 16),
    ]:
        ink = lettering(text[key], w, h, size, tuple(colors[0][11]))
        result[y : y + h, x : x + w] = quantize(ink, palettes[0])
    # Mask the Japanese ink separately from the flower rim and shadow.
    stamps = [
        (
            "results_stamp_excellent",
            0,
            84,
            (25, 20, 61, 65),
            12,
            (13, 26, 64, 24),
            ["Excellent!"],
            12,
        ),
        (
            "results_stamp_good",
            86,
            78,
            (24, 20, 52, 63),
            7,
            (10, 28, 58, 26),
            ["Well", "Done!"],
            13,
        ),
        (
            "results_stamp_try",
            166,
            78,
            (18, 18, 58, 70),
            12,
            (14, 23, 50, 36),
            ["Try a", "Little", "Harder!"],
            12,
        ),
    ]
    for key, x, w, bounds, count, area, lines, size in stamps:
        cell = result[252 : 252 + (84 if x == 0 else 80), x : x + w]
        erase = stamp_ink_mask(cell, palettes[0], bounds, count)
        # Sample the original stamp ink from its native central Japanese ink.
        original = colors[0][cell[erase]]
        candidates = original[
            (original[:, 3] == 255) & (original[:, :3].min(axis=1) < 170)
        ]
        if not len(candidates):
            raise ValueError("Missing original grading-stamp ink")
        color = tuple(candidates[np.argmin(candidates[:, :3].sum(axis=1))])
        cell[erase] = 255
        l, t, aw, ah = area
        ink = lettering(text[key], aw, ah, size, color, lines)
        mask = ink[:, :, 3] > 0
        if np.any(cell[t : t + ah, l : l + aw][mask] != 255):
            raise ValueError(
                "English grading-stamp lettering touches the original flower rim: "
                + key
            )
        target = colors[0][cell[t : t + ah, l : l + aw]].copy()
        alpha = ink[:, :, 3:4].astype(float) / 255
        target[:, :, :3] = np.rint(
            target[:, :, :3] * (1 - alpha) + ink[:, :, :3] * alpha
        )
        target[:, :, 3] = 255
        tile = cell[t : t + ah, l : l + aw]
        tile[mask] = quantize(target, palettes[0])[mask]
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        for index, c in enumerate(colors):
            Image.fromarray(c[result], "RGBA").save(
                folder / ("results-hud-%d.png" % index)
            )
    return swizzle(result.tobytes(), 512, 352)
