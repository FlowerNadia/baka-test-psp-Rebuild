import os
import shutil
import json
import subprocess
import struct
import tempfile
from pathlib import Path

from tools.src.sc.text_layout import (
    PAGE_PATTERN,
    StoryLayoutError,
    load_glyphs,
    load_story_layout,
    reflow_script,
)
from tools.src.sc.pagination import paginate_scenario
from tools.src.sc.board_layout import (
    load_board_layout,
    load_board_advances,
    reflow_board_script,
)


def _reflow_scripts(
    text_dir, font, glyphs, story_profile, board_profile, board_advances, report
):
    for source in sorted(Path("2_translated/txt").glob("*.txt")):
        is_board = 74 <= int(source.stem) <= 83
        report["scenario_profiles"][source.name] = "board" if is_board else "story"
        try:
            if is_board:
                text, changes = reflow_board_script(
                    source.read_text(encoding="utf-8"),
                    glyphs,
                    board_advances,
                    board_profile["BOARD_BODY_WIDTH"],
                )
            else:
                text, changes = reflow_script(
                    source.read_text(encoding="utf-8"),
                    font,
                    glyphs,
                    max_pixels=story_profile["STORY_SOURCE_WIDTH"],
                    max_cells=story_profile["STORY_GRID_COLUMNS"],
                    max_rows=None,
                )
        except StoryLayoutError as error:
            report["errors"][source.name] = error.issues
            if error.changes:
                report["reflowed"][source.name] = error.changes
            continue
        (text_dir / source.name).write_text(text, encoding="utf-8")
        if changes:
            report["reflowed"][source.name] = changes


def _verify_scenario(source, text_dir, glyphs):
    data = source.read_bytes()
    if len(data) < 0x2010 or len(data) % 0x800:
        raise ValueError("Unaligned or incomplete scenario: {}".format(source))
    lanes = list(struct.iter_unpack("<QQ", data[:-16]))
    checksum = struct.pack(
        "<QQ",
        *(
            (0x1111111111111111 + sum(lane[index] for lane in lanes))
            & 0xFFFFFFFFFFFFFFFF
            for index in range(2)
        ),
    )
    if data[-16:] != checksum:
        raise ValueError("Invalid encoded scenario checksum: {}".format(source))
    original = (Path("1_extracted/sc") / source.name).read_bytes()
    if data[:0x90] != original[:0x90]:
        raise ValueError("Scenario header/voice IDs changed: {}".format(source))
    record_count = struct.unpack_from("<I", data, 0x84)[0]
    pages = {
        int(match.group(2)): match
        for match in PAGE_PATTERN.finditer(
            (text_dir / (source.stem + ".txt")).read_text(encoding="utf-8")
        )
    }
    if set(pages) != set(range(record_count)):
        raise ValueError(
            "Translation page IDs do not match scenario: {}".format(source)
        )
    for record_index in range(record_count):
        offset = 0x2000 + struct.unpack_from("<I", data, 0x90 + record_index * 4)[0]
        if offset % 2 or offset < 0x2000 or offset + 4 > len(data) - 16:
            raise ValueError("Invalid scenario record offset: {}".format(source))
        if struct.unpack_from("<HH", data, offset) != (0xFFF0, record_index):
            raise ValueError("Scenario dialogue IDs changed: {}".format(source))
        page = pages[record_index]
        speaker = page.group(1).splitlines()[1]
        try:
            words = [glyphs[character] for character in speaker] + [0xFFFF]
            words.extend(
                0xFFFE if character == "\n" else glyphs[character]
                for character in page.group(3)
            )
        except KeyError as error:
            raise ValueError(
                "Unverified translation glyph in {} page {}".format(
                    source, record_index
                )
            ) from error
        expected_text = struct.pack("<{}H".format(len(words)), *words)
        body_start = offset + 4
        body_end = body_start + len(expected_text)
        if data[body_start:body_end] != expected_text:
            raise ValueError(
                "Encoded wording changed in {} page {}".format(source, record_index)
            )
        if body_end + 2 > len(data) - 16 or struct.unpack_from("<H", data, body_end)[
            0
        ] not in (0xFFFB, 0xFFFD):
            raise ValueError(
                "Dialogue terminator changed in {} page {}".format(source, record_index)
            )
    return data, pages


def sc_encode():
    print("encode  sc/*.bin....")
    font = Path("3_patched/DATA/lt.bin").read_bytes()
    glyphs = load_glyphs("tools/TableTool/baka_table.csv")
    story_profile = load_story_layout()
    board_profile = load_board_layout()
    board_advances = load_board_advances()
    report = {
        "profile": story_profile,
        "board_profile": board_profile,
        "scenario_profiles": {},
        "reflowed": {},
        "continuations": {},
        "errors": {},
    }
    with tempfile.TemporaryDirectory(
        prefix="baka-sc-", dir="2_translated"
    ) as temporary:
        text_dir = Path(temporary) / "txt"
        encoded_dir = Path(temporary) / "sc"
        text_dir.mkdir()
        _reflow_scripts(
            text_dir, font, glyphs, story_profile, board_profile, board_advances, report
        )
        os.makedirs("4_build", exist_ok=True)
        Path("4_build/story-layout-report.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
        )
        if report["errors"]:
            raise ValueError(
                "Story layout needs a larger verified runtime profile; see 4_build/story-layout-report.json. "
                "Existing encoded scenarios were not replaced."
            )
        subprocess.run(
            [
                "tools/baka/Baka.exe",
                "1_extracted/sc",
                str(text_dir),
                str(encoded_dir),
            ],
            check=True,
        )
        expected = {source.name for source in Path("1_extracted/sc").glob("*.bin")}
        actual = {source.name for source in encoded_dir.glob("*.bin")}
        if actual != expected:
            raise ValueError("Scenario encoder returned an incomplete member set")
        for source in encoded_dir.glob("*.bin"):
            data, pages = _verify_scenario(source, text_dir, glyphs)
            rows = (
                board_profile["BOARD_BODY_ROWS"]
                if 74 <= int(source.stem) <= 83
                else story_profile["STORY_ROWS"]
            )
            paginated, continuations = paginate_scenario(data, pages, glyphs, rows)
            source.write_bytes(paginated)
            if continuations:
                report["continuations"][source.name] = continuations
        Path("4_build/story-layout-report.json").write_text(
            json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
        )
        if Path("2_translated/sc").exists():
            shutil.rmtree("2_translated/sc")
        shutil.move(str(encoded_dir), "2_translated/sc")
    print(
            "Reflowed {} dialogue pages".format(
            sum(len(changes) for changes in report["reflowed"].values())
        )
    )


if __name__ == "__main__":
    sc_encode()
