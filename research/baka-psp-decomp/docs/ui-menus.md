# UI and text data

Addresses are PSP virtual addresses; `+` offsets are hex bytes. Text below is about storage and layout; translations live in the workbooks.

## Replacing menu art

| Screen | Draw entrypoint / data | What moves with the label |
|---|---|---|
| Title | [08883A38](../decomp/src/08883A38_title_menu_draw_rows.c); resource 18 | Selected sprites 4-9, ordinary sprites 10-15. Five visible positions, two different scrolling tables at `08940C92`/`08940C9C`. Center row starts at (312,128): only 168 pixels to the screen edge before padding. |
| Options | [08881568](../decomp/src/08881568_options_menu_draw.c) | `089409B8`: nine 12-byte rows, three `(u16 sprite, s16 X)` pairs; IDs >=80 skipped. `08940B20`: 16-byte highlight/label records. Row pitch 28; selected UV adds `0x00100000`. |
| System menu | [08889534](../decomp/src/08889534_system_menu_draw_overlay.c); resource 3 | `08947A28`: two `0x5C` layouts. Entry action ID is also the label sprite ID. IDs 4/5 append sprite 6 by width. Preserve IDs; unused rows must trail because highlight Y uses raw index. |
| Prompts | [08888414](../decomp/src/08888414_sprite_dialog_draw.c); resource 4 | `08947AE0`: 50 records of `0x28`; sprite sequences do not wrap. Answer sprites 18/19 are 100 pixels apart. |
| Save/load | [0886D45C](../decomp/src/0886D45C_save_menu_draw_grid.c), [0886DE14](../decomp/src/0886DE14_save_menu_draw_slot_details.c) | 5 x 2 cells at (108,124), pitch 72; frames 60 x 56. Detail panel 348 x 72 at (108,36), date Y=50, kind Y=68. Empty-slot details have a separate draw path. |

System layout: frame style `+00`, s16 X/Y `+04/+06`, u16 W/H `+08/+0A`; list origin `+14/+16`, count `+18`, eight 8-byte entries at `+1C` (ID `+00`, s16 X adjustment `+02`, prompt ID `+04`). Highlight width is `2*(240-X)-24`, where X includes the item offset minus 4.

Prompt record: frame fields through `+10`, s16 text X adjustment `+14`, effect `+16`, eight u16 sprite IDs `+18`. IDs >=83 are skipped, not terminators. Pieces advance by their rectangle width ([088876CC](../decomp/src/088876CC_sprite_dialog_draw_piece.c)). Effects can add separate text/numbers: [08887B18](../decomp/src/08887B18_sprite_dialog_draw_800_lines.c) and [08887C88](../decomp/src/08887C88_sprite_dialog_draw_73_lines.c) draw 800 and 73. Reordering answers also changes returned choices; inspect the caller of [088875A4](../decomp/src/088875A4_sprite_dialog_poll.c).

Options values are separate art ([08881B84](../decomp/src/08881B84_options_draw_value_art.c)). Voice sublist UVs at `08940BD8` and widths at `08940C18` must agree. Seven rows use pitch 28. Selection wraps at 11, while system options initialize 13 character flags; those counts serve different purposes. Live settings start at `08AEBA80+15F4` (volume bytes, voice policy, text/reveal speed, skip, install). Row 6's exact caption remains unverified; its handler changes the second reveal-speed lookup.

### Finding the texture

`0893A920` has 16-byte resource entries: texture pointer `+00`, pointer to 8-byte rectangles `+04`, packed UV pointer `+08`, count `+0C`. UV is U in the low halfword, V in the high. Rectangle third halfword supplies X advance. The active sprite resource and bound texture can differ; start with [08823374](../decomp/src/08823374_sprite_draw_id_at.c) and [08822FA4](../decomp/src/08822FA4_sprite_set_active_resource.c).

Rectangle `+00/+02` dimensions and `+04/+06` advances can differ: nine-slice stepping uses the former, simple strips the latter. Composite draws may check only the first ID, so all three/nine entries must remain contiguous and valid. [08827EAC](../decomp/src/08827EAC_sprite_turn_cache_quad.c) caches by ID alone; switching banks with the same ID can retain old dimensions.

| Loader | Pack / offset table | Slices -> resources |
|---|---|---|
| [088803E8](../decomp/src/088803E8_title_assets_ready.c) | 0 / `08948580` | 11 -> 20, 12 -> 18, 13 + artwork variant -> 19 |
| [08881204](../decomp/src/08881204_title_load_step.c) | 2 / `089485D8` | 3 -> 12, 2 -> 17 |
| [0886E190](../decomp/src/0886E190_save_menu_load_assets_tick.c) | 3/4 / `089485E8` | 5-9 -> 35,37,38,39,41; 36 derives a whitened palette from 35 |
| [0886A69C](../decomp/src/0886A69C_install_menu_load_backdrop_tick.c) | 8 / `089486A8` | 1 -> 42 |
| [08878AB0](../decomp/src/08878AB0_setup_load_resources_tick.c) | 10 / `089486B0` | 6-11 -> 100,101,102,104,106,107; help uses 108 |

A slice is pack base + indexed u32 offset. [0888D26C](../decomp/src/0888D26C_asset_decode_slice_step.c)'s third argument is a **chunk destination stride**, not total output size. Choice bars ([0880E81C](../decomp/src/0880E81C_choice_draw_row_frame.c)) use resource 6 and a 416-pixel middle span; end caps add width beyond that.

## Editing fixed glyph strings

Pointer cells are little-endian u32 addresses to u16 glyph streams. Payload ranges exclude alignment padding; banks are tightly packed. See [glyph encoding](text-render.md#encode-glyph-ids) and [UI block mechanics](text-render.md#edit-ui-string-blocks) before expanding entries.

| Text | Pointer array | IDs | Payload [start,end) |
|---|---|---|---|
| Board labels/prompts (bank 0) | `0895B108` | 0-128 | `0893D870-0893DEC8` |
| Tile help (1) | `0895B30C` | 0-9 | `0893DEC8-0893E00C` |
| Card names (2) | `0895B334` | 0-35 | `0893E00C-0893E1A8` |
| Card effects (3) | `0895B3C4` | 0-33 | `0893E1A8-0893E7B4` |
| Gallery | `0895B650` | 0-20 | `0893FA9E-0893FBF0` |
| OP/characters/ED | `0895B6A8` | 0-11 | `0893FCCE-0893FD4C` |
| Tracks | `0895B6D8` | 0-10 | `0893FD98-0893FE4E` |
| Setup help | `0895B708` | 0-20 | `0893FE50-089407B0` |

`0895B44C` points to banks 0-3 then NULL. [088574B8](../decomp/src/088574B8_text_block_lookup_string.c) bounds neither bank nor ID. Card names 34/35 have no corresponding effect; the separate card-record fallback at [08858618](../decomp/src/08858618_board_get_card_record.c) does not protect string lookup. Gallery/track arrays have trailing NULLs; OP/character/ED runs directly into tracks. Symbol extents are not string extents (gallery begins ten bytes inside `D_0893FA94`).

The default extension at `08940CC8` does not establish a reliable reading for glyph `0D8E`; verify the loaded font. See [font replacement](text-render.md#replace-glyph-bitmaps) for strides, palettes and remapping.

### Board text consumers

| Consumer | Text source / layout |
|---|---|
| [088422DC](../decomp/src/088422DC_board_build_tile_info.c) tile information | Tile title/help; nine-cell title. |
| [08838C1C](../decomp/src/08838C1C_board_build_card_player_prompt.c) player prompt | Bank 0 ID 60 at (177,16), resource 61. |
| [08858B70](../decomp/src/08858B70_card_use_prompt_prepare_tick.c) / [0885B044](../decomp/src/0885B044_card_info_prepare_tick.c) card | Title/effect; title centering assumes seven cells. |
| [0883FFEC](../decomp/src/0883FFEC_exam_build_subject_notice.c) subject notice | IDs 104,105+subject,128. |
| [0883FD04](../decomp/src/0883FD04_exam_build_score_comparison.c) score units | Immediate glyphs, outside the string bank. |

### Setup and extras

Setup categories in [08878150](../decomp/src/08878150_setup_lookup_help_text.c) start at indices 0,1,10,11,12; only the final index is checked against 21. Scratch at pointer `08AEEFF0`: metrics `+48000`, stream `+4801C` (0x800 bytes), pixels `+4881C` (0x10000-byte writeback).

| Builder | Words / cell pixels | Layout constraint |
|---|---|---|
| [0887D624](../decomp/src/0887D624_setup_render_player_count_prompt.c) player count | 20 / 18 | Panel (124,106) |
| [0887BF54](../decomp/src/0887BF54_setup_render_stage_info.c) stage | 100 / 14 | Heading centered in 14 cells at Y=152; body starts row 2 |
| [0887B148](../decomp/src/0887B148_setup_render_end_condition_prompt.c) end conditions | 20 / 18 | Panel (131,63) |
| [0887DDD0](../decomp/src/0887DDD0_setup_render_turn_order_prompt.c) turn order | 100 / 18 | Panel (140,136) |
| [088797D8](../decomp/src/088797D8_setup_init_character_panel.c) character | 100 / 14 | Heading centered in nine cells; body starts row 1, Y=176 |

**Keep `FFFE` after stage/character headings.** [088781FC](../decomp/src/088781FC_setup_character_heading_length.c) and [08878248](../decomp/src/08878248_setup_stage_heading_length.c) scan for it without stopping at `FFFF`. Appending a break later in the builder cannot fix a missing source marker. No editable player-name buffer was established: [0887A184](../decomp/src/0887A184_setup_character_input_tick.c) selects character IDs and [08878294](../decomp/src/08878294_setup_commit_selections.c) commits them. This does not rule out a keyboard elsewhere.

Extras render six gallery/OP rows capped at 15 glyphs ([08870AD0](../decomp/src/08870AD0_render_gallery_title_rows.c), [08873530](../decomp/src/08873530_render_opening_character_ending_rows.c)); fallback entries are 20/11. Tracks ([08875B3C](../decomp/src/08875B3C_render_track_title_rows.c)) cap rows at 20 with fallback 10 and retain an incoming row. Scratch stream/pixels are `+48800/+49000`, 18-pixel cells. [08875EE4](../decomp/src/08875EE4_extras_draw_scrolling_track_title.c) scrolls titles of 14+ glyphs after 60 ticks, using length x 18 and a 234-pixel maximum span.

Copy/measurement behavior is covered by [UI block mechanics](text-render.md#edit-ui-string-blocks). Setup's 100-word allowance is not a line-width budget.

## PSP utility strings (UTF-8 + NUL)

| Target | Source addresses / pointer cells | Destination payload limit |
|---|---|---|
| Screenshot title ([08831420](../decomp/src/08831420_screenshot_init_params.c)) | `0893BEA8` | 127 bytes |
| Install ([0886A8D8](../decomp/src/0886A8D8_gamedata_install_init_params.c)) | `0893EE90`, `0893EEC8`, `0893EEE0` | 127 / 127 / 1023 |
| Save metadata ([0886C0C8](../decomp/src/0886C0C8_savedata_fill_sfo_text.c)) | `0893F22C->0893F1F8`, `0893F244->0893F230`, `0893F2D0->0893F248` | 127 / 127 / 1023 |
| Dialog ([0886F02C](../decomp/src/0886F02C_savedata_message_tick.c), [0888E294](../decomp/src/0888E294_psp_msg_dialog_set_text.c)) | 11 format pointers at `0893F724` | 511 bytes after substitution |

These limits describe destinations, not space at the source. Original save-metadata title/subtitle/detail symbols span only **52/20/136 bytes**, including terminator and padding, versus destination payload limits of 127/127/1023 bytes. Save detail reads **1023 bytes even past NUL** into a temporary before bounded copying: relocated storage must keep that span readable. Install initializer constructs source addresses directly; updating the nearby pointer copies at `0893EEC4/0893EEDC/0893EF0C` alone misses it.

Space templates `0893F31C`/`0893F3F0` retain `%dKB`. Dialog 100 chooses a size from save work `+658/+664`, defaulting to 800 on the second template; direct 101 passes no explicit integer argument, reachability unverified. IDs 102-106 cover size/check/save/load/delete failures; 107/108 install failure/interruption; 109 deletion utility; 110 or 2 interruption. Formatting into 512 bytes only explicitly terminates when result <512. Install read warnings use `0893F110` -> `0893EF20/0893EFF0/0893F058`.

Keep identifiers `NPJH50680`, `BAKATEST_DATA`, `BAKATEST_INST`, `BAKATEST`, `SYSTEM.BIN`, `SAVE.BIN` and path formats separate from displayed text.

## Save previews

See [capture and preview limits](text-render.md#surfaces-and-preview-capture) for rendering mechanics and [save data](save-data.md) for snapshot bank layout.
