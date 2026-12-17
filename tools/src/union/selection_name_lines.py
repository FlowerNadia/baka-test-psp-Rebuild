"""Two-line selection names from the character sheet."""

import json
import os
from pathlib import Path

import freetype
import numpy as np
from PIL import Image

from tools.src.union.battle_names import load_battle_names
from tools.src.union.indexed_texture import quantize, swizzle, unswizzle
from tools.src.union.map_legend import compile_map_legend
from tools.src.union.player_count import compile_player_suffix
from tools.src.union.setup_parameters import compile_setup_parameters

FONT = os.path.join(os.environ.get("WINDIR", "C:/Windows"), "Fonts", "arialbd.ttf")
FONT_SIZE, LINE_HEIGHT, BASELINE = 11, 12, 9
NAME_AREA = (136, 34, 68, 162)
AUX_AREAS = [(438, 184, 74, 18), (464, 166, 48, 18)]


def line_mask(text):
    if not isinstance(text, str) or not text.strip() or "\n" in text:
        raise ValueError("Selection name must be a nonempty string without newlines")
    face = freetype.Face(FONT)
    face.set_pixel_sizes(0, FONT_SIZE)
    if face.size.x_ppem != FONT_SIZE or face.size.y_ppem != FONT_SIZE:
        raise ValueError(
            "Selection names require equal horizontal and vertical pixel sizes"
        )
    glyphs = []
    pen = left = right = 0
    for character in text:
        if not face.get_char_index(character):
            raise ValueError("Selection name font lacks " + repr(character))
        face.load_char(character)
        bitmap = face.glyph.bitmap
        pixels = np.asarray(bitmap.buffer, np.uint8).reshape(
            bitmap.rows, abs(bitmap.pitch)
        )[:, : bitmap.width]
        if bitmap.pitch < 0:
            pixels = pixels[::-1]
        x = pen + face.glyph.bitmap_left
        y = BASELINE - face.glyph.bitmap_top
        glyphs.append((x, y, pixels))
        left = min(left, x)
        right = max(right, x + bitmap.width)
        pen += face.glyph.advance.x >> 6
    width = max(right, pen) - left + 3
    if width > 68:
        raise ValueError("Selection name line exceeds its field: " + text)
    mask = np.zeros((LINE_HEIGHT, width), np.uint8)
    for x, y, pixels in glyphs:
        if not pixels.size:
            continue
        x += 2 - left
        h, w = pixels.shape
        if x < 1 or x + w > width - 1 or y < 1 or y + h > LINE_HEIGHT - 1:
            raise ValueError("Selection glyph crosses its sampling gutter: " + text)
        np.maximum(mask[y : y + h, x : x + w], pixels, out=mask[y : y + h, x : x + w])
    return mask


def plan_selection_lines(names=None):
    names = load_battle_names() if names is None else names
    if len(names) != 9:
        raise ValueError("Expected nine selection names")
    rows = []
    parts = {}
    for name in names:
        words = name.split()
        choices = []
        for split in range(1, len(words)):
            lines = [" ".join(words[:split]), " ".join(words[split:])]
            try:
                masks = [line_mask(line) for line in lines]
            except ValueError:
                continue
            choices.append((max(mask.shape[1] for mask in masks), split, lines, masks))
        if not choices:
            raise ValueError("Selection name exceeds its two-line field: " + name)
        _, _, lines, masks = min(choices, key=lambda item: item[:2])
        if " ".join(lines) != name:
            raise ValueError("Selection name wording or spacing changed")
        rows.append(dict(text=name, lines=lines))
        for line, mask in zip(lines, masks):
            parts[line] = dict(text=line, mask=mask)
    shelves = [dict(x=136, y=34 + 12 * i, width=68, used=0) for i in range(13)]
    shelves += [
        dict(x=438, y=184, width=74, used=0),
        dict(x=464, y=166, width=48, used=0),
    ]
    remaining = sorted(parts, key=lambda text: (-parts[text]["mask"].shape[1], text))
    # Fill the restricted shelf first; otherwise a broad shelf can strand
    # the last short line even though all complete names fit the atlas.
    first = next(
        (text for text in remaining if parts[text]["mask"].shape[1] <= 48), None
    )
    if first is None:
        raise ValueError("Selection names need different source packing")
    parts[first]["uv"] = (464, 166)
    shelves[-1]["used"] = parts[first]["mask"].shape[1]
    remaining.remove(first)
    for text in remaining:
        part = parts[text]
        width = part["mask"].shape[1]
        for shelf in shelves:
            if shelf["used"] + width <= shelf["width"]:
                part["uv"] = (shelf["x"] + shelf["used"], shelf["y"])
                shelf["used"] += width
                break
        else:
            raise ValueError(
                "Selection names exceed their reserved source cells"
            )
    for row in rows:
        row["parts"] = [parts[line] for line in row["lines"]]
    return rows, list(parts.values())


def generate_selection_line_layout(
    path="tools/src/eboot/selection_name_lines_layout.inc",
):
    rows, _ = plan_selection_lines()
    lines = [
        "; Generated from full character entries: two U,V,width,height records per name."
    ]
    for row in rows:
        for part in row["parts"]:
            lines.append("    .dh %d,%d,%d,12" % (*part["uv"], part["mask"].shape[1]))
    Path(path).write_text("\n".join(lines) + "\n", encoding="utf-8")


def compile_selection_name_lines(pixels, palette, preview=None):
    if len(pixels) != 512 * 224 or len(palette) != 1024:
        raise ValueError("Unsupported selection-name atlas")
    source = np.frombuffer(unswizzle(pixels, 512, 224), np.uint8).reshape(224, 512)
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    if colors[0, 3] != 0:
        raise ValueError("Selection-name transparent index changed")
    for x, y, w, h in AUX_AREAS:
        if colors[source[y : y + h, x : x + w], 3].any():
            raise ValueError("Selection name source shelf is occupied")
    rows, parts = plan_selection_lines()
    result = source.copy()
    x, y, w, h = NAME_AREA
    result[y : y + h, x : x + w] = 0
    for x, y, w, h in AUX_AREAS:
        result[y : y + h, x : x + w] = 0
    for part in parts:
        mask = part["mask"]
        rgba = np.full((*mask.shape, 4), 255, np.uint8)
        rgba[:, :, 3] = mask
        indices = quantize(rgba, palette)
        indices[mask == 0] = 0
        x, y = part["uv"]
        result[y : y + LINE_HEIGHT, x : x + mask.shape[1]] = indices
    report = []
    contact = Image.new("RGBA", (68 * 3, 24 * 3), "#0070ce")
    for i, row in enumerate(rows):
        for line, part in enumerate(row["parts"]):
            mask = part["mask"]
            x, y = part["uv"]
            indices = result[y : y + LINE_HEIGHT, x : x + mask.shape[1]]
            contact.alpha_composite(
                Image.fromarray(colors[indices]),
                ((i % 3) * 68, (i // 3) * 24 + line * 12),
            )
            # Native field begins one pixel above the first name line.
            for role in range(3):
                for yy, xx in np.argwhere(mask):
                    source_y = 112 + 26 * role + 1 + 12 * line + int(yy)
                    fill = colors[source[source_y, 255]]
                    if fill[3] != 255:
                        raise ValueError("Selection name backing is not opaque")
                    for margin in range(3):
                        sx = int(xx) + margin
                        if sx >= 54 and not np.array_equal(
                            colors[source[source_y, 258 + sx - 54]], fill
                        ):
                            raise ValueError(
                                "Selection name crosses its sloped backing: "
                                + row["text"]
                            )
        report.append(
            dict(
                character=i,
                eboot_entry=25 + i,
                text=row["text"],
                lines=row["lines"],
                source=[
                    dict(uv=part["uv"], size=[part["mask"].shape[1], 12])
                    for part in row["parts"]
                ],
                font="Arial Bold",
                pixel_size=[11, 11],
                baseline=9,
                destination_y_offsets=[-3, 9],
            )
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result]).save(folder / "atlas.png")
        contact.resize((612, 216), Image.Resampling.NEAREST).save(
            folder / "all-names.png"
        )
        (folder / "names.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
        )
    return swizzle(result.tobytes(), 512, 224)


def compile_selection_screen(pixels, palette):
    for compile_text, preview in [
        (compile_map_legend, "4_build/map-legend"),
        (compile_selection_name_lines, "4_build/selection-names"),
        (compile_player_suffix, "4_build/player-count"),
        (compile_setup_parameters, "4_build/setup-parameters"),
    ]:
        pixels = compile_text(pixels, palette, preview=preview)
    return pixels
