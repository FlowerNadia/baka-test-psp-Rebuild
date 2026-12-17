"""Workbook text and the game's prerendered text format."""

import re

import freetype
import numpy
import pandas as pd

FONT_PATH = "tools/src/eboot/FOT-RodinWanpaku Pro EB.otf"


def convertStringtoBakaImage(
    inputStr, stringPosXY, stringSizeXY, numpyImage, isTitleStr=False, maxLineCount=5
):
    face = freetype.Face("./tools/src/eboot/FOT-RodinWanpaku Pro EB.otf")
    inputStr = inputStr.replace("’", "'")
    available_width = stringSizeXY[0] - stringPosXY[0]
    if (
        available_width <= 0
        or numpyImage.shape[0] < stringSizeXY[1]
        or numpyImage.shape[1] < stringSizeXY[0]
    ):
        raise ValueError("Invalid prerendered text surface")
    for font_width in range(11 * 64, 6 * 64 - 1, -8):
        face.set_char_size(font_width, 11 * 64)
        glyphs = {}
        for character in set(inputStr + " "):
            if not face.get_char_index(character):
                raise ValueError("Font has no glyph for {!r}".format(character))
            face.load_char(character)
            bitmap = face.glyph.bitmap
            buffer = numpy.array(bitmap.buffer, dtype=numpy.uint8).reshape(
                (bitmap.rows, abs(bitmap.pitch))
            )[:, : bitmap.width]
            if bitmap.pitch < 0:
                buffer = buffer[::-1]
            glyphs[character] = (
                face.glyph.advance.x >> 6,
                face.glyph.bitmap_left,
                face.glyph.bitmap_top,
                buffer,
            )

        def bounds(line):
            pen = 0
            left = 0
            right = 0
            ascent = 0
            for character in line:
                advance, bearing, top, buffer = glyphs[character]
                left = min(left, pen + bearing)
                right = max(right, pen + bearing + buffer.shape[1], pen + advance)
                ascent = max(ascent, top)
                pen += advance
            return left, right, ascent

        lines = []
        current = ""
        for word in inputStr.split():
            candidate = current + " " + word if current else word
            left, right, ascent = bounds(candidate)
            if not isTitleStr and current and right - left > available_width:
                lines.append(current)
                current = word
            else:
                current = candidate
        if current:
            lines.append(current)
        if len(lines) > (1 if isTitleStr else maxLineCount):
            continue
        placements = []
        fits = True
        for line_index, line in enumerate(lines):
            left, right, ascent = bounds(line)
            if right - left > available_width:
                fits = False
                break
            pen = stringPosXY[0] - left
            if isTitleStr:
                pen += (available_width - (right - left)) // 2
            baseline = stringPosXY[1] + (ascent if isTitleStr else line_index * 14)
            for character in line:
                advance, bearing, top, buffer = glyphs[character]
                start_x, start_y = pen + bearing, baseline - top
                end_x, end_y = start_x + buffer.shape[1], start_y + buffer.shape[0]
                if buffer.size:
                    if (
                        start_x < 0
                        or start_y < 0
                        or end_x > stringSizeXY[0]
                        or end_y > stringSizeXY[1]
                    ):
                        fits = False
                        break
                    placements.append((start_x, start_y, end_x, end_y, buffer))
                pen += advance
        if fits:
            for start_x, start_y, end_x, end_y, buffer in placements:
                numpyImage[start_y:end_y, start_x:end_x] |= buffer
            return numpyImage
    raise ValueError(
        "Text cannot fit {} within {} rows: {!r}".format(
            stringSizeXY, 1 if isTitleStr else maxLineCount, inputStr
        )
    )


def convertnumpyImageArrToASMStr(image):
    """Pack four 8-bit coverage samples into each native 2bpp byte."""
    packed = []
    for row in image:
        for start in range(0, len(row), 4):
            values = [int(row[start + i]) // 64 for i in range(4)]
            packed.append(hex(sum(value << (i * 2) for i, value in enumerate(values))))
    return ".db " + ",".join(packed) if packed else ".db"


def read_eboot_translations(dataframe, expected_count):
    translations = {}
    current_id = None
    for original, translated in dataframe.itertuples(index=False, name=None):
        marker = re.fullmatch(r"ebootStr(\d+)", str(original).strip())
        if marker:
            current_id = int(marker.group(1))
            if current_id in translations or current_id >= expected_count:
                raise ValueError(
                    "Invalid or duplicate EBOOT string ID: {}".format(current_id)
                )
            translations[current_id] = []
            continue
        if current_id is None:
            if not pd.isna(translated):
                raise ValueError("EBOOT translation appears before its source ID")
            continue
        translations[current_id].append("" if pd.isna(translated) else str(translated))
    if set(translations) != set(range(expected_count)):
        raise ValueError("EBOOT source string IDs are incomplete")
    for string_id, lines in translations.items():
        while lines and not lines[0]:
            lines.pop(0)
        while lines and not lines[-1]:
            lines.pop()
    return [translations[string_id] for string_id in range(expected_count)]


def catalog():
    rows = pd.read_excel(
        "scripts/Baka__Test_Portable_Eboot_text.xlsx",
        sheet_name="UI additions",
        usecols="A:C",
    )
    return {row[0]: row[2] for row in rows.itertuples(index=False, name=None)}
