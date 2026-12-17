import csv
import re
from functools import lru_cache

PAGE_PATTERN = re.compile(
    r"(^\[(\d+)\]\n[^\n]*\n\*{10}\n)(.*?)(\n-{20})", re.MULTILINE | re.DOTALL
)
ASCII_GLYPHS = {
    " ": 0,
    "!": 9,
    '"': 10,
    "%": 82,
    "&": 84,
    "'": 12,
    "(": 41,
    ")": 42,
    "*": 85,
    ",": 3,
    "-": 60,
    ".": 4,
    ":": 6,
    "?": 8,
    "\\": 31,
    "~": 32,
}
ASCII_GLYPHS.update({chr(value): value + 0x62 for value in range(48, 58)})
ASCII_GLYPHS.update({chr(value): value + 0x5B for value in range(65, 91)})
ASCII_GLYPHS.update({chr(value): value + 0x55 for value in range(97, 123)})


def load_story_layout(path="tools/src/eboot/story_layout.inc"):
    with open(path, encoding="utf-8") as source:
        profile = dict(
            (name, int(value))
            for name, value in re.findall(
                r"^(STORY_\w+) equ (\d+)$", source.read(), re.MULTILINE
            )
        )
    rows = profile["STORY_ROWS"]
    expected = {3: (199, 20)}
    if (
        rows not in expected
        or (profile["STORY_ORIGIN_Y"], profile["STORY_ROW_STEP"]) != expected[rows]
    ):
        raise ValueError("Unsupported story viewport profile")
    if profile["STORY_GRID_COLUMNS"] != 41 or profile["STORY_SOURCE_WIDTH"] != 354:
        raise ValueError("Story profile exceeds the verified VWF source budget")
    if (
        profile.get("STORY_FRAME_GROW") != 0
        or profile.get("STORY_BODY_FRAME_GROW") != 0
        or profile.get("STORY_LABEL_Y") != 171
    ):
        raise ValueError("Story pagination requires the original dialogue frame")
    if (
        rows * 0x1200 > 0x4800
        or profile["STORY_ORIGIN_Y"] + (rows - 1) * profile["STORY_ROW_STEP"] + 18 > 261
    ):
        raise ValueError("Story profile exceeds the texture or viewport budget")
    return profile


class StoryLayoutError(ValueError):
    def __init__(self, issues, changes):
        self.issues = issues
        self.changes = changes
        super().__init__("{} story pages exceed the layout budget".format(len(issues)))


def load_glyphs(table_path):
    with open(table_path, encoding="utf-8", newline="") as source:
        glyphs = {
            row["sjis"]: int(row["baka-hex-ordered"], 16)
            for row in csv.DictReader(source)
            if row["sjis"]
        }
    glyphs.update(ASCII_GLYPHS)
    return glyphs


@lru_cache(maxsize=4096)
def glyph_metrics(font, glyph):
    record = font[glyph * 0x5C : (glyph + 1) * 0x5C]
    if len(record) != 0x5C:
        raise ValueError("Missing font glyph: {}".format(glyph))
    ink_width = max(
        (
            column + 1
            for row in range(18)
            for column in range(18)
            if (record[row * 5 + column // 4] >> (column % 4 * 2)) & 3
        ),
        default=0,
    )
    return record[0x5B] * 2, ink_width


def measure_line(text, font, glyphs):
    advance = 0
    extent = 0
    for character in text:
        if character not in glyphs:
            raise ValueError("Unverified story character: {!r}".format(character))
        glyph_advance, ink_width = glyph_metrics(font, glyphs[character])
        extent = max(extent, advance + ink_width)
        advance += glyph_advance
    return extent


def reflow_script(text, font, glyphs, max_pixels=354, max_cells=41, max_rows=3):
    changes = []
    issues = []

    def fits(line):
        return len(line) <= max_cells and measure_line(line, font, glyphs) <= max_pixels

    def layout_page(match):
        lines = match.group(3).rstrip("\n").split("\n")
        if (max_rows is None or len(lines) <= max_rows) and all(
            fits(line) for line in lines
        ):
            return match.group(0)
        wrapped = []
        current = ""
        for word in " ".join(lines).split():
            if not fits(word):
                raise ValueError(
                    "Page {} has a word that cannot fit: {!r}".format(
                        match.group(2), word
                    )
                )
            candidate = current + " " + word if current else word
            if current and not fits(candidate):
                wrapped.append(current)
                current = word
            else:
                current = candidate
        if current:
            wrapped.append(current)
        if max_rows is not None and len(wrapped) > max_rows:
            raise ValueError(
                "Page {} needs {} rows, maximum {}".format(
                    match.group(2), len(wrapped), max_rows
                )
            )
        changes.append({"page": match.group(2), "before": lines, "after": wrapped})
        return match.group(1) + "\n".join(wrapped) + "\n" + match.group(4)

    def replace_page(match):
        try:
            return layout_page(match)
        except ValueError as error:
            issues.append(
                {
                    "page": match.group(2),
                    "error": str(error),
                    "text": match.group(3).rstrip("\n").split("\n"),
                }
            )
            return match.group(0)

    output = PAGE_PATTERN.sub(replace_page, text)
    if issues:
        raise StoryLayoutError(issues, changes)
    return output, changes
