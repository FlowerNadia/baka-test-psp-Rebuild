"""PSP indexed textures, palettes and compressed pixel chunks."""

import gzip
import struct

import numpy as np
from PIL import Image


def read_indexed_texture(path, palette_info, pixel_info, original_palette=None):
    bits = {"-pspindex4": 4, "-pspindex8": 8}[pixel_info["format"]]
    width = pixel_info["width"]
    byte_count = sum(pixel_info["gzip_dsizes"])
    row_bytes = width * bits // 8
    height, remainder = divmod(byte_count, row_bytes)
    if remainder or row_bytes % 16 or height % 8:
        raise ValueError("Unsupported swizzled texture dimensions: {}".format(path))
    with Image.open(path) as image:
        if image.mode != "P" or image.size != (width, height):
            raise ValueError(
                "{} must be indexed PNG, {}x{}".format(path, width, height)
            )
        indices = image.tobytes()
        max_index = max(indices, default=0)
        if max_index >= 1 << bits:
            raise ValueError("{} exceeds its {}-bit index budget".format(path, bits))
        colors = image.getpalette("RGB")
        transparency = image.info.get("transparency", b"")
        palette = bytearray()
        for index in range(palette_info["size"] // 4):
            color = colors[index * 3 : index * 3 + 3]
            if len(color) != 3:
                if original_palette is None or index <= max_index:
                    raise ValueError("{} has an incomplete palette".format(path))
                palette.extend(original_palette[index * 4 : index * 4 + 4])
                continue
            alpha = 255
            if isinstance(transparency, int):
                alpha = 0 if index == transparency else 255
            elif index < len(transparency):
                alpha = transparency[index]
            palette.extend(color + [alpha])
    if bits == 4:
        indices = bytes(
            indices[position] | indices[position + 1] << 4
            for position in range(0, len(indices), 2)
        )
    pixels = b"".join(
        indices[(top + row) * row_bytes + left : (top + row) * row_bytes + left + 16]
        for top in range(0, height, 8)
        for left in range(0, row_bytes, 16)
        for row in range(8)
    )
    return bytes(palette), pixels


def read_original_pixels(data, pixel_info):
    chunks = []
    for offset, size, expanded_size in zip(
        pixel_info["chunk_offset"], pixel_info["gzip_csizes"], pixel_info["gzip_dsizes"]
    ):
        start = pixel_info["offset"] + offset
        header = struct.unpack_from("<IIII", data, start)
        chunk = gzip.decompress(data[start + 16 : start + size])
        if header != (expanded_size, 0, 0, 0) or len(chunk) != expanded_size:
            raise ValueError("Invalid original texture chunk at {}".format(start))
        chunks.append(chunk)
    if len(chunks) != pixel_info["chunk"]:
        raise ValueError("Texture chunk metadata is incomplete")
    return b"".join(chunks)


def select_shared_pixels(candidates, original):
    changed = [(path, pixels) for path, pixels in candidates if pixels != original]
    if not changed:
        return original
    selected_path, selected = changed[0]
    for path, pixels in changed[1:]:
        if pixels != selected:
            raise ValueError(
                "Conflicting edits to shared texture indices: {} and {}".format(
                    selected_path, path
                )
            )
    return selected


def swizzle(indices, width, height):
    if width % 16 or height % 8 or len(indices) != width * height:
        raise ValueError("Invalid board texture dimensions")
    return b"".join(
        indices[(top + row) * width + left : (top + row) * width + left + 16]
        for top in range(0, height, 8)
        for left in range(0, width, 16)
        for row in range(8)
    )


def unswizzle(pixels, width, height):
    if width % 16 or height % 8 or len(pixels) != width * height:
        raise ValueError("Invalid board texture dimensions")
    result = bytearray(len(pixels))
    position = 0
    for top in range(0, height, 8):
        for left in range(0, width, 16):
            for row in range(8):
                start = (top + row) * width + left
                result[start : start + 16] = pixels[position : position + 16]
                position += 16
    return result


def quantize(rgba, palette, choices=None):
    colors = np.frombuffer(palette, np.uint8).reshape(-1, 4).astype(np.int64)
    choices = np.arange(len(colors)) if choices is None else np.asarray(choices)
    c = colors[choices].copy()
    c[:, :3] *= c[:, 3:4]
    c[:, 3] *= 255
    target = rgba.astype(np.int64).copy()
    target[:, :, :3] *= target[:, :, 3:4]
    target[:, :, 3] *= 255
    out = (
        ((target[:, :, None, :] - c[None, None, :, :]) ** 2)
        .sum(axis=-1)
        .argmin(axis=-1)
    )
    return choices[out].astype(np.uint8)


def round_outline(mask, radius):
    padded = np.pad(mask, radius)
    result = np.zeros_like(mask)
    for dy in range(-radius, radius + 1):
        for dx in range(-radius, radius + 1):
            if dx * dx + dy * dy <= radius * radius:
                np.maximum(
                    result,
                    padded[
                        radius + dy : radius + dy + mask.shape[0],
                        radius + dx : radius + dx + mask.shape[1],
                    ],
                    out=result,
                )
    return result


def require_gutter(indices, message):
    """Keep neighboring atlas cells out of the texture sampler's border."""
    if (
        indices[0].any()
        or indices[-1].any()
        or indices[:, 0].any()
        or indices[:, -1].any()
    ):
        raise ValueError(message)
