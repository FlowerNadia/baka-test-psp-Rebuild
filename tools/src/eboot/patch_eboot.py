import csv
import json
import os
import struct
import subprocess
from pathlib import Path

import numpy
import pandas as pd

from tools.src.eboot.card_text import (
    TITLE_COUNT,
    TITLE_FIRST,
    TITLE_MARKER,
    prepare_card_text,
)
from tools.src.eboot.delay_slots import audit_delay_slots
from tools.src.eboot.panel_layout import (
    generate_board_choice_layout,
    generate_equipment_popup_layout,
    generate_setup_heading_layout,
    prepare_board_panel_text,
)
from tools.src.eboot.prx_relocations import fix_disabled_call_relocation
from tools.src.eboot.psp_messages import patch_psp_messages, patch_system_metadata
from tools.src.eboot.sale_ui import generate_sale_ui
from tools.src.pr.modal_ui import generate_modal_ui
from tools.src.pr.resident_ui import generate_resident_ui_data
from tools.src.pr.save_results import generate_save_results_text
from tools.src.sc.text_layout import load_story_layout
from tools.src.subtitles.build import generate_subtitles
from tools.src.text import (
    convertnumpyImageArrToASMStr,
    convertStringtoBakaImage,
    read_eboot_translations,
)
from tools.src.union.battle_names import generate_battle_name_layout
from tools.src.union.map_legend import generate_map_legend_layout
from tools.src.union.options_menu import generate_options_layout
from tools.src.union.player_count import generate_player_count_layout
from tools.src.union.ranking_names import generate_ranking_name_layout
from tools.src.union.selection_name_lines import generate_selection_line_layout
from tools.src.union.viewer_labels import generate_viewer_layout


def generateASMTranslation():
    generate_subtitles()
    generate_player_count_layout()
    generate_selection_line_layout()
    generate_map_legend_layout()
    generate_battle_name_layout()
    generate_ranking_name_layout()
    generate_resident_ui_data()
    generate_save_results_text()
    generate_modal_ui()
    generate_viewer_layout()
    generate_options_layout()

    # Start address
    # End address (optional)
    # pointer address (optional)
    # Prepend code, used for prerendering big strings
    # Flag for what type of string, 1==Map select 2==Story select
    listOfEbootStrings = [
        (0x0893FA9E, None, 0x0895B650),
        (0x0893FAB2, None, 0x0895B654),
        (0x0893FAB8, None, 0x0895B658),
        (0x0893FAC6, None, 0x0895B65C),
        (0x0893FAE0, None, 0x0895B660),
        (0x0893FAF2, None, 0x0895B664),
        (0x0893FAFC, None, 0x0895B668),
        (0x0893FB0E, None, 0x0895B66C),
        (0x0893FB24, None, 0x0895B670),
        (0x0893FB30, None, 0x0895B674),
        (0x0893FB40, None, 0x0895B678),
        (0x0893FB50, None, 0x0895B67C),
        (0x0893FB66, None, 0x0895B680),
        (0x0893FB72, None, 0x0895B684),
        (0x0893FB80, None, 0x0895B688),
        (0x0893FB8A, None, 0x0895B68C),
        (0x0893FBA0, None, 0x0895B690),
        (0x0893FBB4, None, 0x0895B694),
        (0x0893FBBE, None, 0x0895B698),
        (0x0893FBDA, None, 0x0895B69C),  # End of album names
        (0x0893FBE0, None),
        (0x0893FBF0, 0x0893FC21),
        (0x0893FC28, 0x0893FC57),
        (0x0893FC88, 0x0893FCA7),
        (0x0893FCCE, None, 0x0895B6A8),  # Start of chapter names
        (0x0893FCD8, None, 0x0895B6AC),
        (0x0893FCE2, None, 0x0895B6B0),
        (0x0893FCEC, None, 0x0895B6B4),
        (0x0893FCF6, None, 0x0895B6B8),
        (0x0893FD00, None, 0x0895B6BC),
        (0x0893FD0A, None, 0x0895B6C0),
        (0x0893FD14, None, 0x0895B6C4),
        (0x0893FD1E, None, 0x0895B6C8),
        (0x0893FD28, None, 0x0895B6CC),
        (0x0893FD32, None, 0x0895B6D0),  # End of chpater names
        (0x0893FD3C, 0x0893FD4F),
        (0x0893FD7A, 0x0893FD97),
        (0x0893FD98, None, 0x0895B6D8),  # Music track names
        (0x0893FDA6, None, 0x0895B6DC),
        (0x0893FDB6, None, 0x0895B6E0),
        (0x0893FDC6, None, 0x0895B6E4),
        (0x0893FDD6, None, 0x0895B6E8),
        (0x0893FDEA, None, 0x0895B6EC),
        (0x0893FDF4, None, 0x0895B6F0),
        (0x0893FE02, None, 0x0895B6F4),
        (0x0893FE12, None, 0x0895B6F8),
        (0x0893FE22, None, 0x0895B6FC),
        (0x0893FE2C, 0x0893FE4F),
        (0x0893FE50, None, 0x0895B708),  # プレイ人数を選択してください。#48
        (
            0x0893FE72,
            None,
            0x0895B70C,
            0x2001,
            1,
        ),  # Map 1 Start of map name+description #49
        (0x0893FEF4, None, 0x0895B710, 0x2002, 1),  # Map 2
        (0x0893FF76, None, 0x0895B714, 0x2003, 1),  # Map 3
        (0x0893FFE7, None),  # DLC Map?
        (0x0893FFF6, None, 0x0895B718, 0x2004, 1),  # Map 4
        (0x08940076, None, 0x0895B71C, 0x2005, 1),  # Map 5
        (0x089400F0, None, 0x0895B720, 0x2006, 1),  # Map 6
        (0x08940160, None, 0x0895B724, 0x2007, 1),  # Map 7
        (0x089401E2, None, 0x0895B728, 0x2008, 1),  # Map 8
        (0x08940266, None, 0x0895B72C, 0x2009, 1),  # DLC Map placeholder
        (0x089402EE, None, 0x0895B730),  # Please set the game parameters.
        (0x0894030E, None, 0x0895B734),  # Press the ○ Button to decide the turn order.
        (0x0894032C, None, 0x0895B738, 0x2010, 2),  # Character 1
        (0x089403B4, None, 0x0895B73C, 0x2011, 2),  # Character 2
        (0x08940430, None, 0x0895B740, 0x2012, 2),
        (0x089404B0, None, 0x0895B744, 0x2013, 2),
        (0x08940534, None, 0x0895B748, 0x2014, 2),  # Character 5
        (0x089405B2, None, 0x0895B74C, 0x2015, 2),
        (0x08940636, None, 0x0895B750, 0x2016, 2),
        (0x089406B8, None, 0x0895B754, 0x2017, 2),
        (0x0894073C, None, 0x0895B758, 0x2018, 2),
        # All these strings should be contiguous
        # String 70 and beyond don't terminate with line break 0xFEFF
        (0x0893D870, None, 0x0895B108),
        (0x0893D87E, None, 0x0895B10C),
        (0x0893D892, None, 0x0895B110),
        (0x0893D8A6, None, 0x0895B114),
        (0x0893D8BA, None, 0x0895B118),
        (0x0893D8CE, None, 0x0895B11C),
        (0x0893D8D6, None, 0x0895B120),
        (0x0893D8E0, None, 0x0895B124),
        (0x0893D8EC, None, 0x0895B128),
        (0x0893D8F8, None, 0x0895B12C),
        (0x0893D902, None, 0x0895B130),
        (0x0893D906, None, 0x0895B134),
        (0x0893D90C, None, 0x0895B138),
        (0x0893D916, None, 0x0895B13C),
        (0x0893D91C, None, 0x0895B140),
        (0x0893D922, None, 0x0895B144),
        (0x0893D92C, None, 0x0895B148),
        (0x0893D936, None, 0x0895B14C),
        (0x0893D93C, None, 0x0895B150),
        (0x0893D944, None, 0x0895B154),
        (0x0893D948, None, 0x0895B158),
        (0x0893D950, None, 0x0895B15C),
        (0x0893D95A, None, 0x0895B160),
        (0x0893D964, None, 0x0895B164),
        (0x0893D96E, None, 0x0895B168),
        (0x0893D978, None, 0x0895B16C),
        (0x0893D982, None, 0x0895B170),
        (0x0893D98C, None, 0x0895B174),
        (0x0893D996, None, 0x0895B178),
        (0x0893D9A0, None, 0x0895B17C),
        (0x0893D9AA, None, 0x0895B180),
        (0x0893D9B4, None, 0x0895B184),
        (0x0893D9BE, None, 0x0895B188),
        (0x0893D9C8, None, 0x0895B18C),
        (0x0893D9D2, None, 0x0895B190),
        (0x0893D9DC, None, 0x0895B194),
        (0x0893D9E6, None, 0x0895B198),
        (0x0893D9EC, None, 0x0895B19C),
        (0x0893D9F2, None, 0x0895B1A0),
        (0x0893D9F8, None, 0x0895B1A4),
        (0x0893D9FE, None, 0x0895B1A8),
        (
            0x0893DA04,
            None,
            0x0895B1AC,
        ),  # Contains a pointer? Ghidra might be projecting
        (0x0893DA0A, None, 0x0895B1B0),
        (0x0893DA10, None, 0x0895B1B4),
        (0x0893DA16, None, 0x0895B1B8),
        (0x0893DA1C, None, 0x0895B1BC),
        (0x0893DA46, None, 0x0895B1C0),
        (0x0893DA62, None, 0x0895B1C4),
        (0x0893DA80, None, 0x0895B1C8),
        (0x0893DA96, None, 0x0895B1CC),
        (0x0893DAA8, None, 0x0895B1D0),
        (0x0893DAB2, None, 0x0895B1D4),
        (0x0893DABE, None, 0x0895B1D8),
        (0x0893DAD4, None, 0x0895B1DC),
        (0x0893DAEC, None, 0x0895B1E0),
        (0x0893DAFA, None, 0x0895B1E4),
        (0x0893DB18, None, 0x0895B1E8),
        (0x0893DB2C, None, 0x0895B1EC),
        (0x0893DB3C, None, 0x0895B1F0),
        (0x0893DB4A, None, 0x0895B1F4),
        (0x0893DB5A, None, 0x0895B1F8),
        (0x0893DB6E, None, 0x0895B1FC),
        (0x0893DB88, None, 0x0895B200),
        (0x0893DBA2, None, 0x0895B204),
        (0x0893DBAA, None, 0x0895B208),
        (0x0893DBBE, None, 0x0895B20C),
        (0x0893DBC4, None, 0x0895B210),
        (0x0893DBCC, None, 0x0895B214),
        (0x0893DBD2, None, 0x0895B218),
        (0x0893DBD8, None, 0x0895B21C),
        (0x0893DBDE, None, 0x0895B220),
        (0x0893DBEA, None, 0x0895B224),
        (0x0893DBF0, None, 0x0895B228),
        (0x0893DBFA, None, 0x0895B22C),
        (0x0893DC00, None, 0x0895B230),
        (0x0893DC06, None, 0x0895B234),
        (0x0893DC0E, None, 0x0895B238),
        (0x0893DC14, None, 0x0895B23C),
        (0x0893DC1C, None, 0x0895B240),
        (0x0893DC28, None, 0x0895B244),
        (0x0893DC32, None, 0x0895B248),
        (0x0893DC3C, None, 0x0895B24C),
        (0x0893DC46, None, 0x0895B250),
        (0x0893DC54, None, 0x0895B254),
        (0x0893DC5E, None, 0x0895B258),
        (0x0893DC68, None, 0x0895B25C),
        (0x0893DC74, None, 0x0895B260),
        (0x0893DC7E, None, 0x0895B264),
        (0x0893DC84, None, 0x0895B268),
        (0x0893DC88, None, 0x0895B26C),
        (0x0893DC8C, None, 0x0895B270),
        (0x0893DC90, None, 0x0895B274),
        (0x0893DC94, None, 0x0895B278),
        (0x0893DC98, None, 0x0895B27C),
        (0x0893DC9C, None, 0x0895B280),
        (0x0893DCA0, None, 0x0895B284),
        (0x0893DCA4, None, 0x0895B288),
        (0x0893DCA8, None, 0x0895B28C),
        (0x0893DCAC, None, 0x0895B290),
        (0x0893DCB0, None, 0x0895B294),
        (0x0893DCBA, None, 0x0895B298),
        (0x0893DCD8, None, 0x0895B29C),
        (0x0893DCF6, None, 0x0895B2A0),
        (0x0893DD0C, None, 0x0895B2A4),
        (0x0893DD16, None, 0x0895B2A8),
        (0x0893DD22, None, 0x0895B2AC),
        (0x0893DD32, None, 0x0895B2B0),
        (0x0893DD42, None, 0x0895B2B4),
        (0x0893DD52, None, 0x0895B2B8),
        (0x0893DD62, None, 0x0895B2BC),
        (0x0893DD72, None, 0x0895B2C0),
        (0x0893DD82, None, 0x0895B2C4),
        (0x0893DD92, None, 0x0895B2C8),
        (0x0893DDA6, None, 0x0895B2CC),
        (0x0893DDB8, None, 0x0895B2D0),
        (0x0893DDCA, None, 0x0895B2D4),
        (0x0893DDDA, None, 0x0895B2D8),
        (0x0893DDEE, None, 0x0895B2DC),
        (0x0893DE02, None, 0x0895B2E0),
        (0x0893DE14, None, 0x0895B2E4),
        (0x0893DE26, None, 0x0895B2E8),
        (0x0893DE38, None, 0x0895B2EC),
        (0x0893DE4A, None, 0x0895B2F0),
        (0x0893DE5C, None, 0x0895B2F4),
        (0x0893DE72, None, 0x0895B2F8),
        (0x0893DE84, None, 0x0895B2FC),
        (0x0893DE96, None, 0x0895B300),
        (0x0893DEA8, None, 0x0895B304),
        (0x0893DEBA, None, 0x0895B308),
        (0x0893DEC8, None, 0x0895B30C),
        (0x0893DEF0, None, 0x0895B310),
        (0x0893DF12, None, 0x0895B314),
        (0x0893DF34, None, 0x0895B318),
        (0x0893DF56, None, 0x0895B31C),
        (0x0893DF78, None, 0x0895B320),
        (0x0893DF8C, None, 0x0895B324),
        (0x0893DFB0, None, 0x0895B328),
        (0x0893DFCE, None, 0x0895B32C),
        (0x0893DFEC, None, 0x0895B330),
        (0x0893E00C, None, 0x0895B334),
        (0x0893E016, None, 0x0895B338),
        (0x0893E020, None, 0x0895B33C),
        (0x0893E02A, None, 0x0895B340),
        (0x0893E034, None, 0x0895B344),
        (0x0893E03E, None, 0x0895B348),
        (0x0893E048, None, 0x0895B34C),
        (0x0893E054, None, 0x0895B350),
        (0x0893E062, None, 0x0895B354),
        (0x0893E06C, None, 0x0895B358),
        (0x0893E078, None, 0x0895B35C),
        (0x0893E080, None, 0x0895B360),
        (0x0893E088, None, 0x0895B364),
        (0x0893E094, None, 0x0895B368),
        (0x0893E0A0, None, 0x0895B36C),
        (0x0893E0AC, None, 0x0895B370),
        (0x0893E0B8, None, 0x0895B374),
        (0x0893E0C6, None, 0x0895B378),
        (0x0893E0D0, None, 0x0895B37C),
        (0x0893E0E0, None, 0x0895B380),
        (0x0893E0EC, None, 0x0895B384),
        (0x0893E0F6, None, 0x0895B388),
        (0x0893E102, None, 0x0895B38C),
        (0x0893E10A, None, 0x0895B390),
        (0x0893E116, None, 0x0895B394),
        (0x0893E120, None, 0x0895B398),
        (0x0893E12A, None, 0x0895B39C),
        (0x0893E136, None, 0x0895B3A0),
        (0x0893E13E, None, 0x0895B3A4),
        (0x0893E14C, None, 0x0895B3A8),
        (0x0893E156, None, 0x0895B3AC),
        (0x0893E162, None, 0x0895B3B0),
        (0x0893E172, None, 0x0895B3B4),
        (0x0893E17E, None, 0x0895B3B8),
        (0x0893E18C, None, 0x0895B3BC),
        (0x0893E19A, None, 0x0895B3C0),
        (0x0893E1A8, None, 0x0895B3C4),
        (0x0893E1DC, None, 0x0895B3C8),
        (0x0893E210, None, 0x0895B3CC),
        (0x0893E244, None, 0x0895B3D0),
        (0x0893E278, None, 0x0895B3D4),
        (0x0893E2AC, None, 0x0895B3D8),
        (0x0893E2E0, None, 0x0895B3DC),
        (0x0893E302, None, 0x0895B3E0),
        (0x0893E324, None, 0x0895B3E4),
        (0x0893E35C, None, 0x0895B3E8),
        (0x0893E396, None, 0x0895B3EC),
        (0x0893E3C0, None, 0x0895B3F0),
        (0x0893E402, None, 0x0895B3F4),
        (0x0893E43C, None, 0x0895B3F8),
        (0x0893E476, None, 0x0895B3FC),
        (0x0893E4A2, None, 0x0895B400),
        (0x0893E4CC, None, 0x0895B404),
        (0x0893E4F8, None, 0x0895B408),
        (0x0893E524, None, 0x0895B40C),
        (0x0893E552, None, 0x0895B410),
        (0x0893E580, None, 0x0895B414),
        (0x0893E5A2, None, 0x0895B418),
        (0x0893E5C4, None, 0x0895B41C),
        (0x0893E5F8, None, 0x0895B420),
        (0x0893E620, None, 0x0895B424),
        (0x0893E63C, None, 0x0895B428),
        (0x0893E656, None, 0x0895B42C),
        (0x0893E690, None, 0x0895B430),
        (0x0893E6B2, None, 0x0895B434),
        (0x0893E6E4, None, 0x0895B438),
        (0x0893E700, None, 0x0895B43C),  # Multipe strings in this one?
        (0x0893E73A, None, 0x0895B440),
        (0x0893E75C, None, 0x0895B444),
        # This appears to the final one of the sequence, all strings should be adjacent
        # It also has some extra trailing data at the end
        (0x0893E79E, None, 0x0895B448),
    ]

    ebootXLFilePath = "./scripts/Baka__Test_Portable_Eboot_text.xlsx"

    # "None" is a translated UI value, not an Excel missing-data marker.
    dataframe = pd.read_excel(
        ebootXLFilePath, sheet_name="ebootStrs", usecols="A:B", keep_default_na=False
    )
    ebootStrListEN = read_eboot_translations(dataframe, len(listOfEbootStrings))

    generate_equipment_popup_layout(ebootStrListEN)

    generate_sale_ui(ebootStrListEN)
    generate_board_choice_layout(ebootStrListEN)
    card_effects, card_images = prepare_card_text(
        ebootStrListEN, convertStringtoBakaImage, convertnumpyImageArrToASMStr
    )
    panel_text, panel_metrics, panel_report = prepare_board_panel_text(ebootStrListEN)
    Path("4_build").mkdir(exist_ok=True)
    Path("4_build/board-panel-layout.json").write_text(
        json.dumps(panel_report, indent=2), encoding="utf-8"
    )

    UnicodeToBakaHex = dict()
    with open("tools/TableTool/baka_table.csv", "r", encoding="utf-8") as f:
        csv_data = csv.reader(f, delimiter=",", lineterminator="\n")
        i = 0
        for data in csv_data:
            if i == 0:  # Skip table name
                i += 1
                continue

            if data[8] == "0000":
                data[2] = (
                    " "  # CSV reader mis interprets empty as nothing when it should be space
                )
            UnicodeToBakaHex.update({data[2]: int(data[7], 16)})

    ebootStrPtrDefs = []
    preRenderedImagesDefs = card_images + [panel_metrics]

    normal = """0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ!"#$%&()*+,-./:;<=>?@[\\]^_'{|}~"""
    wide = """０１２３４５６７８９ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ！゛＃＄％＆（）＊＋、ー．／：；〈＝〉？＠［\\］＾＿‘｛｜｝～"""
    ascii2WideMap = dict((x[0], x[1]) for x in zip(normal, wide))

    for i, strings in enumerate(ebootStrListEN):
        strings = panel_text.get(i, card_effects.get(i, strings))
        if not strings:
            if len(listOfEbootStrings[i]) >= 4:
                raise ValueError("Missing prerendered EBOOT translation: {}".format(i))
            continue
        # Check that there is an address for the pointer to the string
        if len(listOfEbootStrings[i]) < 3:
            continue

        bytesOut = bytearray()

        if TITLE_FIRST <= i < TITLE_FIRST + TITLE_COUNT:
            # Nine 14px quads sample a single 120px title bitmap.
            bytesOut.extend(
                struct.pack("<9H", TITLE_MARKER + i - TITLE_FIRST, *([0] * 8))
            )
            strings = []

        for line_index, curString in enumerate(strings):
            for char in curString:
                if char == " ":
                    b = struct.pack("<H", 0x0000)
                    bytesOut.extend(b)
                else:
                    if ord(char) < 255:
                        wideKanaVer = ascii2WideMap[char]
                    else:
                        wideKanaVer = char
                    hexValue = UnicodeToBakaHex[wideKanaVer]
                    b = struct.pack("<H", hexValue)
                    bytesOut.extend(b)
            # Setup prose needs its trailing break. Board strings need breaks
            # between workbook lines; dropping them joins card effects together.
            if i < 70 or line_index + 1 < len(strings):
                b = struct.pack(
                    "<H",
                    0xFFFE,
                )
                bytesOut.extend(b)
        b = struct.pack("<H", 0xFFFF)
        bytesOut.extend(b)

        if len(listOfEbootStrings[i]) >= 4:
            escapeCode = listOfEbootStrings[i][3]
            b = struct.pack("<H", escapeCode)
            bytesOut = bytearray(b) + bytesOut
            # Pre render the string and then generate an image
            titleStr = ""
            bodyStr = ""
            for curString in strings:
                if titleStr == "":
                    titleStr = curString
                    continue
                if curString == "":
                    continue
                if bodyStr != "":
                    bodyStr += " "
                bodyStr += curString

            image = None
            if listOfEbootStrings[i][4] == 1:
                totalSize = (192, 116)
                image = numpy.zeros((totalSize[1], totalSize[0]), dtype=numpy.uint8)

                image = convertStringtoBakaImage(
                    titleStr, (0, 11), totalSize, image, isTitleStr=True
                )
                image = convertStringtoBakaImage(
                    bodyStr, (14, 48), totalSize, image, isTitleStr=False
                )
            else:  # 2
                totalSize = (
                    168,
                    77,
                )  # Make sure x is a multiple of 4 because each byte contains 4 values
                # Each line is 14 pixels tall, title lines plus 4
                image = numpy.zeros((totalSize[1], totalSize[0]), dtype=numpy.uint8)

                # Profile band: 68px heading, 2px gap, 100px subject.
                titleSegmentSize = (100, 77)
                image = convertStringtoBakaImage(
                    titleStr, (0, 2), titleSegmentSize, image, isTitleStr=True
                )
                image = convertStringtoBakaImage(
                    bodyStr, (0, 26), totalSize, image, isTitleStr=False, maxLineCount=4
                )

            dbStringStart = "global_ebootIMG" + str(i) + ":\n"
            dbStrOut = convertnumpyImageArrToASMStr(image)
            finalStrOut = dbStringStart + dbStrOut + "\n"
            preRenderedImagesDefs.append(finalStrOut)

        ebootDefStr = f"global_ebootStr{i}:\n.db  {','.join(map(hex, bytesOut))}\n"
        pointerOrg = hex(listOfEbootStrings[i][2])
        ebootPtrStr = (
            f".org {pointerOrg}\n" f"  .word global_ebootStr{i}-0x8804000\n.endorg\n"
        )

        ebootStrPtrDefs.append([ebootDefStr, ebootPtrStr])

    definitions = "".join(
        ".autoregion\n" + definition + ".endautoregion\n"
        for definition in [pair[0] for pair in ebootStrPtrDefs] + preRenderedImagesDefs
    )
    pointers = "".join(pair[1] for pair in ebootStrPtrDefs)
    Path("tools/src/eboot/ebootstringsDEF.asm").write_text(definitions)
    Path("tools/src/eboot/ebootstringsPTR.asm").write_text(pointers)
    return ebootStrListEN


def patch_eboot():
    print("patch EBOOT.BIN")
    load_story_layout()

    # decrypt eboot
    print("Decrypting eboot...")
    os.makedirs("1_extracted", exist_ok=True)
    os.makedirs("3_patched/SYSDIR", exist_ok=True)
    os.makedirs("3_patched/DATA", exist_ok=True)
    subprocess.run(
        [
            "tools/DecEboot/deceboot.exe",
            "0_original/SYSDIR/EBOOT.BIN",
            "1_extracted/EBOOT.BIN",
        ],
        check=True,
    )

    # Catalog validation reads the clean native recipes, including on a fresh build.
    entries = generateASMTranslation()

    generate_setup_heading_layout(entries)

    # insert vwf function
    print("Inserting vwf function...")
    audit_folder = Path("3_patched/previews/delay-slots")
    audit_folder.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        [
            "tools/Armips/armips.exe",
            "tools/src/eboot/EBOOT.asm",
            "-sym",
            str(audit_folder / "linked.sym"),
            "-temp",
            str(audit_folder / "expanded.asm"),
            "-erroronwarning",
        ],
        check=True,
    )
    # Armips emits only the last requested symbol format. Keep a single output
    # and copy that exact map for the existing debugger/validation consumers.
    Path("tools/src/subtitles/generated/runtime.sym").write_bytes(
        (audit_folder / "linked.sym").read_bytes()
    )
    fix_disabled_call_relocation("1_extracted/EBOOT.BIN", "3_patched/SYSDIR/EBOOT.BIN")

    patch_psp_messages()

    patch_system_metadata()

    audit_delay_slots(audit_folder / "expanded.asm", audit_folder / "linked.sym")


if __name__ == "__main__":
    patch_eboot()
