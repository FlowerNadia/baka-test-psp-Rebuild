"""Render editable blackboard rules into the original indexed background.

Use the native photograph/palette, remove only the original chalk strokes,
and perspective-project a separately rendered text layer onto the board.
"""

import json
import os
from pathlib import Path

import freetype
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

from tools.src.union.indexed_texture import swizzle, unswizzle

SPEC = "scripts/blackboard_rules.json"
WIDTH, HEIGHT = 512, 272


def load_spec(path=SPEC):
    spec = json.loads(Path(path).read_text(encoding="utf-8"))
    if len(spec["rules"]) != 4 or any(
        not isinstance(t, str) or not t.strip() for t in spec["rules"]
    ):
        raise ValueError("The blackboard must contain four nonempty rules")
    return spec


def remove_original_chalk(rgb):
    """Normalized local interpolation keeps the existing board lighting/grain.

    The mask is limited to the original Japanese lettering. Adaptive support
    avoids holes inside dense glyphs; unmasked source pixels are untouched.
    """
    gray = np.asarray(Image.fromarray(rgb, "RGB").convert("L"))
    region = np.zeros((HEIGHT, WIDTH), bool)
    region[38:166, 74:435] = True
    mask = (
        np.asarray(
            Image.fromarray(((gray > 172) & region).astype(np.uint8) * 255).filter(
                ImageFilter.MaxFilter(5)
            )
        )
        > 0
    )
    valid = (~mask).astype(np.uint8) * 255
    result, pending = rgb.copy(), mask.copy()
    for radius in [3, 6, 12, 24]:
        weight = (
            np.asarray(
                Image.fromarray(valid).filter(ImageFilter.BoxBlur(radius))
            ).astype(float)
            / 255
        )
        take = pending & (weight > 0.15)
        for channel in range(3):
            source = Image.fromarray((rgb[:, :, channel] * (~mask)).astype(np.uint8))
            total = np.asarray(source.filter(ImageFilter.BoxBlur(radius))).astype(float)
            result[:, :, channel][take] = np.clip(
                total[take] / weight[take], 0, 255
            ).astype(np.uint8)
        pending[take] = False
    if pending.any():
        raise ValueError("Original chalk cleanup has unsupported pixels")
    return result, mask


def text_layer(spec):
    scale = 4
    width, height = spec["plane_size"]
    if (
        min(
            width,
            height,
            spec["font_size"],
            spec["horizontal_scale"],
            spec["line_height"],
            spec["max_line_width"],
        )
        <= 0
        or spec["top"] < 0
        or spec["paragraph_gap"] < 0
        or spec["check_x"] < 0
        or spec["check_x"] + 11 >= spec["text_x"]
        or spec["text_x"] + spec["max_line_width"] > width
    ):
        raise ValueError(
            "Invalid blackboard layout; text and checks must fit inside the plane"
        )
    font_path = spec["font"].replace("{WINDIR}", os.environ.get("WINDIR", "C:/Windows"))
    face = freetype.Face(font_path)
    for rule in spec["rules"]:
        if any(not face.get_char_index(c) for c in rule if not c.isspace()):
            raise ValueError("Blackboard rule contains an unsupported glyph")
    font = ImageFont.truetype(font_path, spec["font_size"] * scale)
    layer = Image.new("L", (width * scale, height * scale))
    draw = ImageDraw.Draw(layer)
    cursor, report = spec["top"], []
    for rule in spec["rules"]:
        lines = []
        for explicit_line in rule.splitlines():
            current = ""
            for word in explicit_line.split():
                if (
                    font.getlength(word) / scale * spec["horizontal_scale"]
                    > spec["max_line_width"]
                ):
                    raise ValueError("Blackboard word exceeds the line width")
                candidate = current + " " + word if current else word
                if (
                    font.getlength(candidate) / scale * spec["horizontal_scale"]
                    > spec["max_line_width"]
                ):
                    lines.append(current)
                    current = word
                else:
                    current = candidate
            if current:
                lines.append(current)
        if " ".join(lines).split() != rule.split():
            raise ValueError("Blackboard wrapping changed the rule wording")
        start = cursor
        # Draw the chalk check independently; the font need not contain U+2713.
        x, y = spec["check_x"] * scale, (cursor + 2) * scale
        draw.line(
            [(x, y + 5 * scale), (x + 3 * scale, y + 9 * scale), (x + 11 * scale, y)],
            fill=232,
            width=scale + 1,
            joint="curve",
        )
        for line in lines:
            box = font.getbbox(line, anchor="lt")
            ink = Image.new(
                "L", (box[2] - box[0] + 2 * scale, box[3] - box[1] + 2 * scale)
            )
            ImageDraw.Draw(ink).text(
                (scale - box[0], scale), line, font=font, fill=255, anchor="lt"
            )
            ink = ink.crop(ink.getbbox())
            ink = ink.resize(
                (round(ink.width * spec["horizontal_scale"]), ink.height),
                Image.Resampling.LANCZOS,
            )
            if (
                ink.width > spec["max_line_width"] * scale
                or ink.height > spec["line_height"] * scale
            ):
                raise ValueError(
                    "A blackboard line exceeds its paint bounds; edit the layout, not the wording"
                )
            if cursor * scale + ink.height > height * scale - 4 * scale:
                raise ValueError(
                    "Blackboard text exceeds the panel height"
                )
            layer.paste(ink, (spec["text_x"] * scale, cursor * scale))
            cursor += spec["line_height"]
        report.append({"text": rule, "lines": lines, "top": start, "bottom": cursor})
        cursor += spec["paragraph_gap"]
    return layer, report


def project_layer(layer, quad):
    scale = 4
    source = [(0, 0), (layer.width, 0), (layer.width, layer.height), (0, layer.height)]
    target = [(x * scale, y * scale) for x, y in quad]
    matrix, values = [], []
    for (x, y), (u, v) in zip(target, source):
        matrix.extend(
            [[x, y, 1, 0, 0, 0, -u * x, -u * y], [0, 0, 0, x, y, 1, -v * x, -v * y]]
        )
        values.extend([u, v])
    coefficients = np.linalg.solve(np.asarray(matrix, float), np.asarray(values, float))
    transformed = layer.transform(
        (WIDTH * scale, HEIGHT * scale),
        Image.Transform.PERSPECTIVE,
        tuple(coefficients),
        Image.Resampling.BICUBIC,
    )
    return np.asarray(transformed.resize((WIDTH, HEIGHT), Image.Resampling.LANCZOS))


def compile_blackboard(pixels, palette, spec=None, preview=None):
    spec = load_spec() if spec is None else spec
    indices = np.frombuffer(unswizzle(pixels, WIDTH, HEIGHT), np.uint8).reshape(
        HEIGHT, WIDTH
    )
    colors = np.frombuffer(palette, np.uint8).reshape(256, 4)
    original = colors[indices, :3]
    clean, erased = remove_original_chalk(original)
    layer, report = text_layer(spec)
    alpha = project_layer(layer, spec["board_quad"]).astype(np.float32) / 255
    target = np.rint(
        clean * (1 - alpha[:, :, None])
        + np.asarray(spec["chalk_rgb"]) * alpha[:, :, None]
    ).astype(np.uint8)
    owned = erased | (alpha > 0)
    result = indices.copy()
    ys, xs = np.where(owned)
    opaque = colors[:, 3] == 255
    choices = np.flatnonzero(opaque)
    for start in range(0, len(ys), 2048):
        y, x = ys[start : start + 2048], xs[start : start + 2048]
        distance = (
            (
                target[y, x, None, :].astype(np.int32)
                - colors[None, choices, :3].astype(np.int32)
            )
            ** 2
        ).sum(axis=2)
        result[y, x] = choices[distance.argmin(axis=1)]
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(colors[result], "RGBA").save(folder / "blackboard.png")
        Image.fromarray(clean, "RGB").save(folder / "clean-board.png")
        Image.fromarray(np.asarray(layer)).save(folder / "editable-text-plane.png")
        (folder / "layout-report.json").write_text(
            json.dumps(report, indent=2), encoding="utf-8"
        )
    return swizzle(result.tobytes(), WIDTH, HEIGHT)


if __name__ == "__main__":
    from tools.src.union.indexed_texture import read_original_pixels

    info = json.loads(Path("1_extracted/cgs/01074.json").read_text())
    data = Path("1_extracted/union/01074.bin").read_bytes()
    entry = info["content"]["pallete"][0]
    palette = data[entry["offset"] : entry["offset"] + entry["size"]]
    compile_blackboard(
        read_original_pixels(data, info["content"]["pixel"][0]),
        palette,
        preview="4_build/blackboard",
    )
    print("Rendered blackboard to 4_build/blackboard/blackboard.png")
