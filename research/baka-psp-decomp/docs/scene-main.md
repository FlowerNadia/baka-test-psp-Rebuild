# Scenes, resources and audio

## Finding the screen

`08930B98` is the scene table: 25 entries, stride 12, first word pointing to `(enter,tick,leave)`. IDs below share callback sets; unknown screen names are left as IDs.

| IDs | Tick entrypoint | Use |
|---|---|---|
| 0,16 | [08817F90](../decomp/src/08817F90_asset_bootstrap_step.c) | Boot assets |
| 1 | [0887EF60](../decomp/src/0887EF60_scene_1_tick.c) | Scene 1 |
| 2 | [0888111C](../decomp/src/0888111C_scene_2_tick.c) | Title |
| 3 | [088171B8](../decomp/src/088171B8_scenario_scene_tick.c) | Story dialogue |
| 4,5 | [08868470](../decomp/src/08868470_save_menu_tick.c) | Save / load (5 selects load mode) |
| 6 | [08866DAC](../decomp/src/08866DAC_savedata_delete_scene_tick.c) | Savedata deletion |
| 7 | [08880248](../decomp/src/08880248_scene_7_tick.c) | Options |
| 8,12 | `08866764`, ops `0893ED30` | Targets `08866694/08866764/0886672C` are not function starts in the database |
| 9,11 | [08865ED0](../decomp/src/08865ED0_savedata_load_flow_tick.c) | Savedata load flow |
| 10 | [08866D58](../decomp/src/08866D58_scene_10_tick.c) | Scene 10 |
| 13,14 | [088674E8](../decomp/src/088674E8_scene_13_14_tick.c) | Install |
| 15 | [0886FE54](../decomp/src/0886FE54_scene_15_tick.c) | Scene 15 |
| 17 | [088182E8](../decomp/src/088182E8_scene_17_tick.c) | Session reset path |
| 18 | [08869B98](../decomp/src/08869B98_snapshot_resume_staged_session.c) | Restore staged snapshot |
| 19 | [08837D78](../decomp/src/08837D78_scene_19_tick.c) | Board |
| 20,21,23 | [0887870C](../decomp/src/0887870C_setup_scene_tick.c) | Player/setup screens |
| 22 | [0881998C](../decomp/src/0881998C_scene_22_tick.c) | Results |
| 24 | [08817C20](../decomp/src/08817C20_scene_24_tick.c) | Prompt with character animation |

Title choices 0-5 request scenes **5,17,21,7,9,13** ([08880F0C](../decomp/src/08880F0C_title_depart_request_scene.c)). Choice 4 sets return ID 15 before scene 9; the intermediate load flow prevents assigning its final caption from this request alone.

For transitions, watch requested s16 `089730B4`, active `089730B6`, previous request `089730B8`, return byte `089730CB`. [0882B13C](../decomp/src/0882B13C_scene_request_change.c) accepts IDs below 25 without checking a lower bound. Multiple requests in one tick can overwrite the scene to leave with an intermediate ID that never entered. Requesting the current ID does not re-enter it.

[0882AFB4](../decomp/src/0882AFB4_scene_main_loop.c) calls leave/enter on change, then tick (update and draw together). A request during enter can redirect that tick; requests during tick normally apply next iteration. [0882C388](../decomp/src/0882C388_game_end_frame.c) draws fades before submission, then swaps vertex banks and services screenshot/end-frame hooks. An overlay drawn by an end-frame hook is already after submission. The display is 480 x 272 with stride 512.

## Startup assets and load stalls

Boot starts with requested == active == 0, so the first tick **skips enter**. [08817F90](../decomp/src/08817F90_asset_bootstrap_step.c) uses four bytes at `08957E90`: phase, request state, bootstrapped flag, request index. Completion requests scene 9 first time, scene 1 later, with return ID 10.

`08957E94` has three 16-byte descriptors `(ID, checksum span, read argument, destination)`:

| ID | Span | Read argument | Destination pointer cell |
|---|---|---|---|
| 10 | `0x4E800` | `0x9D` | `08AEEFE8` |
| 11 | `0xA5800` | `0x14B` | `08AEEFF4` |
| 12 | `0xD2000` | `0x1A4` | `08AEEFF8` |

[0882B1D0](../decomp/src/0882B1D0_asset_verify_dual_checksum.c) checks two interleaved 64-bit sums against the last 16 bytes. A modified startup asset can keep retrying here. [0882C9AC](../decomp/src/0882C9AC_asset_start_read.c) converts sector counts to bytes with `<<11` on queued reads; expansion also needs the sector tables. [08831B2C](../decomp/src/08831B2C_asset_inflate_gzip_block.c) is a separate wrapper: size word first, gzip stream at block +0x10.

Slot-cache lookup [0881B178](../decomp/src/0881B178_slot_cache_lookup_address.c) shares key 3 across slots 3,4,6. `089587E0` has four `0x10` descriptors (s16 count, u16 sector capacity, base, keys, cursor); block addresses use capacity x 2048. Cache enable is slot state `0896AC30+3B1`. `+3B9` is a secondary selector whose visual meaning remains uncertain.

## Scene 3 buffers and routing

[08819C58](../decomp/src/08819C58_allocate_game_resource_buffers.c) allocates 0x1B000 bytes at pointer `08AEEFEC`; [0881641C](../decomp/src/0881641C_scenario_init_buffers.c) assigns the file at live state `08AEDEB0+C84`, script base at `+C8C` and separate 0x2BE000 work allocation at `+C90`. The [scenario member budget](script-interpreter.md#scenario-member-budget) covers the input ceiling; [surface layout](text-render.md#surfaces-and-preview-capture) covers bitmap boundaries. Offset tables and commands belong in [scenario bytecode](script-interpreter.md#locate-and-relocate-the-text), glyph/grid limits in [text layout](text-render.md#fit-text-into-the-existing-layouts).

`08AED0B0` is the saved session (0xDFC reset span); options live at `08AEBA80`. Runtime flags `08AEEB78+04` hold the scenario ID; the initial loader accepts IDs below 85.

Scene 3 phase byte `08AEDEB0+C5C == 7` enters [08817228](../decomp/src/08817228_scenario_play_frame.c). Stop fades can pause script updates while drawing continues. Play selector `08AEEB70+03` indexes `08957E18`: script, backlog, overlay two, overlay three. Exit mode `08AEEB70+02 == 1` routes `08AEDEB0+955` values 0/1/2 to save/load/options (4/5/7); mode 2 routes to snapshot scene 18.

## Board events and their consumers

Reaction indices, overlay kinds, text-bank IDs and voice IDs are separate spaces.

- [0885BD10](../decomp/src/0885BD10_board_reaction_try_begin.c) gates reactions with `0893EAF0[index]`: selectors 0-9, events 0-84. Failure to show can be the probability gate. [08847CB0](../decomp/src/08847CB0_board_opponent_tile_tick.c) connects opponent tiles to dialogue/battle; [08849A78](../decomp/src/08849A78_board_wheel_and_move_tick.c) requests events `0x29/0x2A` after repeated low/high wheel results.
- [0885B80C](../decomp/src/0885B80C_scenario_load_indexed_scene_step.c) loads scenario member `0x4A+selector` (group 1) at shared scratch +0x10000. Table B is member +0x2000; PC is `B + read_u32_le(B+4*event) + 2`. **The skipped u16 is unresolved; preserve it.** Label temporary at scratch +0x18000 is only 0x6000 past B, a potential overlap when growing entries. Group 6 member 13 supplies frame palette/image slices 8/17.
- [0885BA44](../decomp/src/0885BA44_board_reaction_dispatch_token.c) sends unknown words to the 14-pixel glyph path. `FFF0` contains a skipped parameter and an inline label ending in its own `FFFF`; it does not end the event. `FF68` supplies relative voice then speaker; [0885C53C](../decomp/src/0885C53C_scene_play_relative_voice.c) checks base, offset and sum below 2755. Body draw is [0885D8B4](../decomp/src/0885D8B4_scene_draw_dialogue_rows.c); short labels use the limits in the UI notes.
- [08851138](../decomp/src/08851138_board_event_overlay_begin.c) starts an overlay at `08B0FE98`; update/draw tables are `0895AD08/0895AD3C`. Caller-observed kinds: 1 checkpoint/exam, 2 skip, 3 lap, 4 match end, 5/6 warp, 7 tile change, 8 price raise, 9/10 group gain/loss, 11 cash loss, 12 landing case 9. Pairings to indirect handlers were inferred without a table dump; the random-direction handler's mapping to 12 remains tentative.
- [088564D0](../decomp/src/088564D0_board_round_event_tick.c) runs round events from board turn stage 10. Intro/outro reaction tables are `0893D740/0893D760`; card 33 enables the mode and changes music via [08854A8C](../decomp/src/08854A8C_board_round_event_set_enabled.c).

## Resource consumers for painted labels

| Consumer | Data to follow |
|---|---|
| [0883A8C4](../decomp/src/0883A8C4_board_load_assets_step.c) board objects | Group 6 member 12: 35 palette/image pairs at i / i+45; [0883A7B8](../decomp/src/0883A7B8_board_upload_extra_sprites_step.c) adds ten pairs i+35 / i+80 for slots `0x2C-0x35`. Scratch +0x40000 is still live during loading. |
| [0883B080](../decomp/src/0883B080_board_load_background_chunks_step.c) backgrounds | Group 6 member 17+map. `0893C138`: eight signed column/row pairs; low-byte product capped at 20. 0x400-byte palettes, 0x22000-byte images at buffer +0x5000; draw [0883C23C](../decomp/src/0883C23C_board_draw_background_chunks.c) uses 512 x 272 pieces, column-major, from slot 79. |
| [0883A4B4](../decomp/src/0883A4B4_board_load_map_object_texture_step.c) map objects | Member 15, slices map / map+8, slot 99; palette 0x400 then image 0x40000. Object positions/counts: eight 0x44-byte rows at `0893C178`. |
| [0886092C](../decomp/src/0886092C_battle_draw_result_banner.c) battle banner | Group 6 member 14, especially slice `0x16`; totals/damage use decimal sprite styles 16/15. |
| [0881877C](../decomp/src/0881877C_scene22_load_results_assets_step.c) results | Scene 22: group 6 member 11, resources 109/110. |
| [088174F4](../decomp/src/088174F4_scene24_load_prompt_assets_step.c) prompt | Scene 24: group 6 member 25, resources 111/112 and BLC character. |

[0888DCF0](../decomp/src/0888DCF0_texture_load_group4_step.c) finds a group-4 slice table after palette bytes (0 for format 0, 0x400 for 32, otherwise 0x40) plus 0x1400. Count is the first word's low byte; u32 slice offsets are relative to the table. [0888D9C8](../decomp/src/0888D9C8_asset_load_paletted_slices_step.c) instead places its table immediately after a 0x400 palette. Swizzled uploads ([0882FC58](../decomp/src/0882FC58_texture_upload_region_rows.c)) work in 128-byte blocks eight rows high and truncate remainders. Do not infer one pack layout from the other.

## Audio IDs and waits

`08972C48` contains 12 runtime slots of 0x44 bytes, config pointer `+330`, resident banks `+334/+338`, secondary resident count byte `+442`, stream selectors `+448/+44C`. [08828C54](../decomp/src/08828C54_audio_init_channels.c) receives config `089355E0`. Config's first two u16 values select `SOUND_VOL`/`VOICE_VOL`.

Streams ([088294F4](../decomp/src/088294F4_audio_play_stream_id.c)) use base/count pairs at config **byte offset `0x08+4*channel`**; channel 2 on the first selector uses `+48`, unmatched selectors use `+4C`. Submitted ID is base + local ID; saved slot ID remains local. Zero volume suppresses ordinary playback, and a success return does not prove a clip played. Resident effects ([08829AA4](../decomp/src/08829AA4_audio_play_resident_id.c)) pass local IDs directly: primary count at config `+0A+4*channel`, secondary at manager `+442`. Secondary group-stop uses config `+2A` instead; these limits are not interchangeable.

[088299A0](../decomp/src/088299A0_voice_play_dialogue_id.c) plays dialogue on channel 2, [08829A60](../decomp/src/08829A60_voice_play_channel3_cue.c) cues channel 3, resident effects use 4-11. Channel 0 has a separate queue/loop path ([088298D4](../decomp/src/088298D4_audio_start_channel0_queue.c)); music is inferred from consumers. [0882A58C](../decomp/src/0882A58C_msg_voice_slots_finished.c) waits for idle on both 2/3, while [0882A6A0](../decomp/src/0882A6A0_voice_poll_stop_fades.c) checks **pending stop fades**. [0882A864](../decomp/src/0882A864_audio_channel_get_centiseconds.c) reports centiseconds; [0882A788](../decomp/src/0882A788_audio_channel_get_time.c) uses a 60-based conversion. Fade duration units remain unverified. [08813194](../decomp/src/08813194_msg_play_voice_if_enabled.c) also applies speaker (<13), voice (<0xAC3), script and save-option gates.

## Source caveats

Some C files contain adjacent bodies and conflicting local prototypes. In [08821698](../decomp/src/08821698_game_main.c), scene API `0893B6B8+08` stops runtime and `+0C` loops despite misleading local names. Heap API `0893BE50+04` allocates: some local structs call it free ([0882F8C4](../decomp/src/0882F8C4_texture_init_memory_bases.c) stores the returned texture pointer). [0886ED58](../decomp/src/0886ED58_savedata_read_named_file_tick.c) has a void declaration in one decompilation even though callers consume status. These are ABI uncertainties to retain when using the C as a starting point.

Source and compiler provenance: the [project note](../README.md), [function records](../decomp/functions.tsv) and [compiler ranges](../decomp/compiler_ranges.json).
