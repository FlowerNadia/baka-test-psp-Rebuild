"""Workbook-driven lettering for the five Japanese board-card faces."""

import json
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from tools.src.union.board_labels import SIGN_FONT, SUBJECT_FONT
from tools.src.union.indexed_texture import (
    quantize,
    read_original_pixels,
    swizzle,
    unswizzle,
)

FACE_SPECS = {
    8: ("card_face_buyout", (9, 34, 90, 80)),
    15: ("card_face_buyout", (9, 34, 90, 80)),
    23: ("card_face_purchase_price", (14, 17, 84, 46)),
    24: ("card_face_money_held", (23, 23, 74, 41)),
    27: ("card_face_equalize", (10, 30, 88, 64)),
}


def decode_faces(original, metadata):
    palettes = []
    indices = []
    images = []
    for p, pix in zip(metadata["content"]["pallete"], metadata["content"]["pixel"]):
        if pix["format"] != "-pspindex8" or (pix["width"], pix["height"]) != (128, 128):
            raise ValueError("Unsupported native card-face texture")
        pal = original[p["offset"] : p["offset"] + p["size"]]
        idx = np.frombuffer(
            unswizzle(read_original_pixels(original, pix), 128, 128), np.uint8
        ).reshape(128, 128)
        palettes.append(pal)
        indices.append(idx)
        images.append(np.frombuffer(pal, np.uint8).reshape(256, 4)[idx])
    if len(images) != 36:
        raise ValueError("Expected all 36 card faces")
    return palettes, indices, images


def patterned_backing(images, target, box, kind, protected=None):
    """Copy clean native dots at their original row and horizontal phase.

    Explicit art exclusion bounds matter: antialiased lettering is often the
    same pale pink as the background and cannot be rejected by hue alone.
    The gray base shares the pink base's dot pattern. Its color transform is
    fitted only against corresponding unobscured native background pixels.
    """
    excluded = {
        10: [(61, 18, 90, 41), (15, 28, 78, 59), (12, 49, 90, 81), (20, 87, 98, 111)],
        17: [(0, 0, 58, 23), (27, 20, 77, 73), (12, 70, 88, 92)],
        23: [(12, 16, 86, 47), (24, 47, 80, 106)],
        27: [(9, 12, 89, 64), (25, 58, 80, 98)],
    }
    donors = list(excluded)
    valid = []
    for i in donors:
        mask = np.zeros((128, 128), bool)
        mask[12:116, 12:85] = True
        for l, t, r, b in excluded[i]:
            mask[t:b, l:r] = False
        valid.append(mask)

    def sample(x, y):
        for distance in range(0, 8):
            found = []
            for sx in [x] if distance == 0 else [x - 11 * distance, x + 11 * distance]:
                if not 12 <= sx < 85:
                    continue
                found.extend(
                    images[i][y, sx] for i, m in zip(donors, valid) if m[y, sx]
                )
            if found:
                return np.median(found, axis=0)
        raise ValueError("No clean native card backing at %d,%d" % (x, y))

    gray_fit = None
    if kind == "gray":
        # Card 12 has a clear top and side rails. Exclude its sign, blue card,
        # white framing, and turn counter from the paired color observations.
        observations = []
        values = []
        for y in range(14, 87):
            for x in range(13, 84):
                if y >= 20 and x != 13:
                    continue
                pink = sample(x, y)[:3]
                gray = images[12][y, x, :3].astype(float)
                if np.ptp(gray) > 4 or gray.mean() < 100 or gray.mean() > 240:
                    continue
                observations.append([1, *pink[1:]])
                values.append(gray.mean())
        gray_fit = np.linalg.lstsq(
            np.asarray(observations), np.asarray(values), rcond=None
        )[0]
    l, t, r, b = box
    result = np.empty((b - t, r - l, 4), np.uint8)
    for y in range(t, b):
        for x in range(l, r):
            if protected is not None and protected[y, x]:
                result[y - t, x - l] = images[target][y, x]
                continue
            if kind == "gray" and (x < 14 or x >= 88):
                result[y - t, x - l] = images[12][y, x]
                continue
            color = sample(x, y)
            if gray_fit is not None:
                color = np.array(
                    [np.clip(np.dot([1, *color[1:3]], gray_fit), 0, 255)] * 3 + [255]
                )
            result[y - t, x - l] = np.rint(color).astype(np.uint8)
    return result


def coin_backing(image, box):
    """Recover the coin's smooth gold shading around its small printed label."""
    yy, xx = np.mgrid[16:46, 20:78]
    rgb = image[16:46, 20:78, :3].astype(float)
    valid = (
        (rgb[:, :, 0] >= 245)
        & (rgb[:, :, 1] >= 185)
        & (rgb[:, :, 2] >= 60)
        & (rgb[:, :, 2] <= 190)
    )
    l, t, r, b = box
    valid[max(0, t - 16) : b - 16, max(0, l - 20) : r - 20] = False

    def terms(x, y):
        return np.stack([np.ones_like(x), x, y, x * x, x * y, y * y], axis=-1)

    a = terms(xx / 100, yy / 100)[valid]
    values = rgb[valid]
    if len(a) < 30:
        raise ValueError("Insufficient clean native coin shading")
    for _ in range(3):
        fit = np.linalg.lstsq(a, values, rcond=None)[0]
        error = np.max(np.abs(a @ fit - values), axis=1)
        keep = error < 12
        a, values = a[keep], values[keep]
    yy, xx = np.mgrid[t:b, l:r]
    out = np.empty((b - t, r - l, 4), np.uint8)
    out[:, :, :3] = np.rint(np.clip(terms(xx / 100, yy / 100) @ fit, 0, 255))
    out[:, :, 3] = 255
    return out


def draw_label(text, area, size, fill, stroke, lines=None):
    l, t, w, h = area
    lines = [text] if lines is None else lines
    if " ".join(lines).split() != text.split():
        raise ValueError("Card-face wording changed")
    font = ImageFont.truetype(SIGN_FONT if size <= 13 else SUBJECT_FONT, size)
    out = Image.new("RGBA", (128, 128))
    draw = ImageDraw.Draw(out)
    step = h // len(lines)
    for i, line in enumerate(lines):
        a, b, c, d = font.getbbox(line, stroke_width=1)
        width, height = c - a, d - b
        if width > w - 2 or height > step:
            raise ValueError("Card-face text exceeds its text area: " + text)
        draw.text(
            (l + (w - width) // 2 - a, t + i * step + (step - height) // 2 - b),
            line,
            font=font,
            fill=fill,
            stroke_width=1,
            stroke_fill=stroke,
        )
    return np.asarray(out)


def compile_card_faces(original, metadata, text, preview=None):
    palettes, indices, images = decode_faces(original, metadata)
    changed = {}
    report = []
    for card, (key, box) in FACE_SPECS.items():
        caption = text[key]
        if not isinstance(caption, str) or not caption.strip():
            raise ValueError("Missing card-face translation: " + key)
        source = images[card]
        result = source.copy()
        l, t, r, b = box
        protected = np.zeros((128, 128), bool)
        if card in [8, 15]:
            c = source.astype(int)
            red = (
                (c[:, :, 0] > 60)
                & (c[:, :, 0] > c[:, :, 1] + 10)
                & (c[:, :, 0] > c[:, :, 2] + 10)
            )
            padded = np.pad(red, 1)
            fringe = np.zeros_like(red)
            for dy in range(3):
                for dx in range(3):
                    fringe |= padded[dy : dy + 128, dx : dx + 128]
            protected = red | (fringe & (c[:, :, :3].max(axis=2) < 100))
            result[t:b, l:r] = patterned_backing(images, card, box, "gray", protected)
            ink = draw_label(caption, (8, 43, 82, 24), 16, (64, 72, 80, 255), "white")
        elif card == 23:
            result[t:b, l:r] = patterned_backing(images, card, box, "pink")
            ink = draw_label(
                caption,
                (14, 17, 70, 28),
                13,
                (64, 72, 80, 255),
                "white",
                caption.split(),
            )
        elif card == 24:
            result[t:b, l:r] = coin_backing(source, box)
            ink = draw_label(caption, (23, 23, 51, 18), 10, "white", (88, 74, 36, 255))
        else:
            protected[58:64, 25:80] = True
            result[t:b, l:r] = patterned_backing(images, card, box, "pink", protected)
            ink = draw_label(caption, (12, 31, 72, 27), 15, "white", (80, 68, 76, 255))
        alpha = ink[:, :, 3:4].astype(float) / 255
        mask = (ink[:, :, 3] > 0) & ~protected
        blended = np.rint(
            result[:, :, :3] * (1 - alpha) + ink[:, :, :3] * alpha
        ).astype(np.uint8)
        result[mask, :3] = blended[mask]
        result[mask, 3] = 255
        result[protected] = source[protected]
        edit = np.zeros((128, 128), bool)
        edit[t:b, l:r] = True
        if np.any(mask & ~edit):
            raise ValueError("Card lettering crosses its owned region")
        output = indices[card].copy()
        quantized = quantize(result, palettes[card])
        output[edit & ~protected] = quantized[edit & ~protected]
        if not np.array_equal(
            output[~edit | protected], indices[card][~edit | protected]
        ):
            raise ValueError("Card artwork outside lettering changed")
        changed[card] = swizzle(output.tobytes(), 128, 128)
        report.append(
            dict(
                card=card,
                key=key,
                text=caption,
                owned_region=box,
                protected_sign_pixels=int(protected.sum()),
            )
        )
        if preview:
            folder = Path(preview)
            folder.mkdir(parents=True, exist_ok=True)
            Image.fromarray(source).save(folder / ("source-%02d.png" % card))
            colors = np.frombuffer(palettes[card], np.uint8).reshape(256, 4)
            Image.fromarray(colors[output]).save(folder / ("card-%02d.png" % card))
    if preview:
        (Path(preview) / "labels.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
        )
    return changed
