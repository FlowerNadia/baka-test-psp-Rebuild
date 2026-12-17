"""Translate the joined native screenshot credit strips without losing credits."""

import gzip
import json
import os
import struct
import zlib
from pathlib import Path

import freetype
import numpy as np
from PIL import Image, ImageDraw, ImageFont

FONT = os.path.join(os.environ.get("WINDIR", "C:/Windows"), "Fonts", "ARIALNB.TTF")
START, END = 0x19000, 0x1C000
PALETTE = 0xA4600


def footer_bitmap(spec):
    text = spec["translation"]
    face = freetype.Face(FONT)
    if (
        not isinstance(text, str)
        or not text.strip()
        or "\n" in text
        or any(not face.get_char_index(c) for c in text)
    ):
        raise ValueError("Copyright notice is empty, multiline, or contains an unsupported glyph")
    font = ImageFont.truetype(FONT, spec["font_size"])
    fill = Image.new("1", (1024, 32))
    outline = Image.new("1", (1024, 32))
    for image, stroke in [(fill, 0), (outline, 1)]:
        ImageDraw.Draw(image).text(
            (8, 16),
            text,
            font=font,
            fill=1,
            stroke_width=stroke,
            stroke_fill=1,
            anchor="ls",
        )
    box = outline.getbbox()
    if not box or box[2] - box[0] > 480 or box[3] - box[1] > 16:
        raise ValueError("Copyright notice is empty or exceeds its 480x16-pixel area")
    white = np.asarray(fill.crop(box), np.uint8)
    edge = np.asarray(outline.crop(box), np.uint8)
    result = np.zeros((16, 480), np.uint8)
    x, y = (480 - edge.shape[1]) // 2, (16 - edge.shape[0]) // 2
    result[y : y + edge.shape[0], x : x + edge.shape[1]] = np.where(
        white, 255, np.where(edge, 1, 0)
    )
    return result


def patch_copyright_footer(path="3_patched/DATA/pr.bin", preview="4_build/copyright"):
    from tools.src.pr.capture_ui import compile_capture_controls
    from tools.src.pr.shared_prompts import compile_shared_prompts
    from tools.src.union.indexed_texture import swizzle, unswizzle

    spec = json.loads(Path("scripts/copyright_footer.json").read_text(encoding="utf-8"))
    resident = bytearray(Path(path).read_bytes())
    count, first, last = struct.unpack_from("<3I", resident, START)
    if count != 1 or first != 16 or last > END - START:
        raise ValueError("Unsupported resident copyright resource")
    raw = zlib.decompress(resident[START + first + 16 : START + last], 31)
    if len(raw) != 256 * 192:
        raise ValueError("Unexpected copyright atlas dimensions")
    palette = np.frombuffer(
        bytes(resident[PALETTE : PALETTE + 1024]), np.uint8
    ).reshape(256, 4)
    if (
        not np.array_equal(palette[0], [0] * 4)
        or not np.array_equal(palette[255], [255] * 4)
        or not np.array_equal(palette[1], [37, 37, 37, 255])
    ):
        raise ValueError(
            "Original credit transparency, white or outline colour changed"
        )
    pixels = np.frombuffer(unswizzle(raw, 256, 192), np.uint8).reshape(192, 256).copy()
    banner = footer_bitmap(spec)
    pixels[:16] = banner[:, :256]
    pixels[158:174, :224] = banner[:, 256:]
    pixels = compile_capture_controls(pixels, palette)
    pixels = compile_shared_prompts(pixels, palette)
    from tools.src.patch_version import version_label, version_spec
    from tools.src.pr.capture_ui import control_bitmap

    x, y, w, h = version_spec()["atlas_cell"]
    if pixels[y : y + h, x : x + w].any():
        raise ValueError("Version badge cell is no longer unused")
    badge = control_bitmap(version_label(), w, h, palette, 10, 12)
    pixels[y : y + h, x : x + w] = badge
    packed = swizzle(pixels.tobytes(), 256, 192)
    compressed = gzip.compress(packed, compresslevel=9, mtime=0)
    finish = (32 + len(compressed) + 15) // 16 * 16
    if finish > END - START:
        raise ValueError(
            "Copyright resource needs relocation; adjacent dialogue art preserved"
        )
    block = bytearray(END - START)
    struct.pack_into("<3I", block, 0, 1, 16, finish)
    struct.pack_into("<4I", block, 16, len(packed), 0, 0, 0)
    block[32 : 32 + len(compressed)] = compressed
    resident[START:END] = block
    Path(path).write_bytes(resident)
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(palette[banner], "RGBA").save(folder / "copyright-footer.png")
        Image.fromarray(palette[badge], "RGBA").save(folder / "version-badge.png")
        (folder / "copyright-layout.json").write_text(
            json.dumps(
                dict(
                    text=spec["translation"],
                    source_rects=[[0, 0, 256, 16], [0, 158, 224, 16]],
                    native_size=[480, 16],
                    ink_bounds=Image.fromarray(banner).getbbox(),
                    compressed_bytes=finish,
                ),
                indent=2,
            )
            + "\n"
        )
