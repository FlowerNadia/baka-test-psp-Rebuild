"""Card title images and effect text layout."""

import numpy

from tools.src.sc.board_layout import load_board_advances
from tools.src.sc.text_layout import load_glyphs

TITLE_FIRST = 209
TITLE_COUNT = 36
TITLE_MARKER = 0x2100
TITLE_WIDTH = 120
TITLE_HEIGHT = 14
TITLE_PADDING_X = 6
EFFECT_FIRST = 245
EFFECT_WIDTH = 154
EFFECT_ROWS = 5


def load_board_glyphs():
    glyphs = load_glyphs("tools/TableTool/baka_table.csv")
    # Match generateASMTranslation's legacy ASCII-to-fullwidth mapping.
    glyphs["'"] = glyphs[chr(0x2018)]
    return glyphs


def font14_advances():
    return [value * 2 for value in load_board_advances()]


def wrap_card_effect(lines, glyphs, advances):
    def width(text):
        return sum(
            advances[glyphs[character]] if glyphs[character] <= 0xCF else 18
            for character in text
        )

    words = " ".join(lines).split()
    wrapped = []
    current = ""
    for word in words:
        if width(word) > EFFECT_WIDTH:
            raise ValueError(
                "Card effect word needs a larger runtime layout: {}".format(word)
            )
        candidate = current + " " + word if current else word
        if current and width(candidate) > EFFECT_WIDTH:
            wrapped.append(current)
            current = word
        else:
            current = candidate
    if current:
        wrapped.append(current)
    if not wrapped or len(wrapped) > EFFECT_ROWS:
        raise ValueError(
            "Card effect is empty or exceeds the available rows: {}".format(
                lines
            )
        )
    if " ".join(wrapped).split() != words:
        raise ValueError("Card effect wording changed during wrapping")
    return wrapped


def prepare_card_text(entries, render_title, pack_image):
    glyphs = load_board_glyphs()
    advances = font14_advances()
    wrapped = {
        index: wrap_card_effect(entries[index], glyphs, advances)
        for index in range(EFFECT_FIRST, EFFECT_FIRST + 34)
    }
    images = []
    for index in range(TITLE_COUNT):
        text = " ".join(entries[TITLE_FIRST + index])
        if not text.strip():
            raise ValueError("Missing full card title {}".format(index))
        image = numpy.zeros((TITLE_HEIGHT, TITLE_WIDTH), dtype=numpy.uint8)
        # The native blue frame is 122px wide. Its centered 120px title band
        # needs real side margins; fitting ink to all 120px touches the border.
        inner_width = TITLE_WIDTH - 2 * TITLE_PADDING_X
        lettering = numpy.zeros((TITLE_HEIGHT, inner_width), dtype=numpy.uint8)
        render_title(
            text, (0, 0), (inner_width, TITLE_HEIGHT), lettering, isTitleStr=True
        )
        image[:, TITLE_PADDING_X : TITLE_WIDTH - TITLE_PADDING_X] = lettering
        images.append("global_card_title_{}:\n{}\n".format(index, pack_image(image)))
    return wrapped, images
