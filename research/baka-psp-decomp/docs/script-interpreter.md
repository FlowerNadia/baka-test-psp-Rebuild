# Scenario bytecode

Edit glyph runs inside parsed records: commands, operands and glyph IDs share a little-endian u16 stream. FFFF has several meanings depending on the record. The [opcode table](#opcode-table) gives lengths and operands; [text-render.md](text-render.md) covers layout and storage.

Source: [script_run_tick](../decomp/src/088050A0_script_run_tick.c). Addresses and byte offsets are hex; counts are decimal unless marked. S = dialogue_script_state at 08AEDEB0, H = scenario_session at 08AED0B0. Descriptive opcode names are local.

## Locate and relocate the text

Read u32 offsets in **bytes**. Read script instructions in **words**. Let B be the pointer in S+C8C and I the separate pointer in S+C88. The loader at 08804CF0 (`dialogue_init_script_state`) (see 08804D00 and 08804F10..08804F44) sets S+00 to B and S+04 to the current word pointer PC.

| Data | Loaded layout | Destination |
|---|---|---|
| Script blob B | u32 offsets at B+4L | Label L points to B+offset. Label 0 is the default entry. 088042F0 (`script_get_text_ptr`) does no visible bounds check. 08804318 (`script_lookup_text_with_hook`) also logs category 3. |
| Index header I | u32 at +00, +04, +08, +0C copied into S+93C..948 | +00 and +08 are offsets from I. +04 and +0C appear to be counts, with no validation here. |
| Messages M | M = I + u32(I+00), cached at S+94C | ID m resolves to B + u32(M+4m). Keep M at I+10 because 08806E18 (`dialogue_restore_history_buffers`) also uses that fixed address. |
| Choice groups Q | Q = I + u32(I+08), cached at S+950 | Group g occupies 0x20 bytes. Preserve first u32, purpose uncertain. Original option ordinal j, starting at zero, points to B + u32(Q+0x20g+4+4j). |

When text grows, relocate **all three sets of B-relative offsets** for moved targets, even options inside an unmoved list. Preserve logical IDs and even PC alignment. Changing the size of I's tables also requires checking its two relative offsets. The first offset alone does not prove the number of labels. Check relocated targets by decoding them again and testing both replay and fresh execution.

## Scenario member budget

[scenario_init_buffers](../decomp/src/0881641C_scenario_init_buffers.c) sets S+C84=F, S+C88=F+80 (I), S+C8C=F+2000 (B). [Allocation](../decomp/src/08819C58_allocate_game_resource_buffers.c) is 0x1B000 bytes at 08AEEFEC: at most 0x19000 remains from B for the label table, commands, text, padding and trailer together. The separate 0x2BE000 work allocation at S+C90 is not the input buffer.

[scenario_load_member_step](../decomp/src/0888CF84_scenario_load_member_step.c) reads the u16 sector count at `08948F40+4*ID+2` for ID<85; reads use count×2048 bytes. An individual member can have a smaller budget than the allocation. Growing it also requires updating the sector metadata and archive placement. The [game trailer](file-archive.md#game-trailer-and-read-sizes) was observed in all 85 stock scripts. The loader invokes scene API +2C indirectly; its binding to checksum helper 0882B1D0 has not been recovered.

## History and read flags

[backlog_build_index](../decomp/src/08811984_backlog_build_index.c) resolves references back into the script; history does not store rendered strings. H+5E4 is a 40-entry ring, 0x0C bytes per record:

| Record offset | Contents |
|---|---|
| +0 / +2 / +4 | u16 ID / auxiliary ID / flags. FFFF ID is unused. Flag 8000 selects choice history; low 12 bits are original ordinal. |
| +6 / +7 | Saved slot animation/speech bytes. |
| +8 / +A / +B | u16 voice ID / speaker byte / S+314 byte. |

H+7C4/+7C5 are next/saved write indices. Resolved entries at S+4A4 have 0x1C stride: +0 B-relative offset, +4 auxiliary ID, +6 choice flag, +C voice, +12/+13 saved bytes. S+910 holds four 8-byte display/playback records. Preserve voice/speaker association when moving text.

[scenario_read_flag_index](../decomp/src/0881A5DC_scenario_read_flag_index.c) takes scenario/local IDs. For scenario<85 and local<count, the 0x0C-byte record at 08931090 supplies u16 base at +0 and count at +2; result is base+local narrowed to u16. Invalid result is 039D. [Read tests](../decomp/src/0881A65C_scenario_read_flag_test.c) address the bitset at system_save_live+11A0 with bound 039D. These persistent bits are separate from the local/global branch flags, whose helpers accept only index zero here. Keep logical message IDs stable for read-skip and saves.

Saved layout blocks (088128E0) copy S+19C→H+1D0 for 5C bytes, S+95C→H+22C for 2D8 bytes, and S+20→H+504 for 20 bytes; initialization restores them. Resume selects H+B4's low-halfword label first, otherwise H+5C through M, with S+C6B suppressing duplicate logging.

## Execution and page boundaries

[script_run_tick](../decomp/src/088050A0_script_run_tick.c) leaves PC on a waiting record. S+0C=1 fetches again; otherwise the tick yields. Returns: 0 yield, 1 transfer via S+C76, 2 end, 3 forced-pass stop. Choice phase diverts to 0880E1C8. The low byte of the tick argument requests fast execution; it stops at choices or if S+C60=0 or H+C2 is nonzero. This is separate from held skip.

`FFF0 m speaker… FFFF body… FFFE body… FFFB` starts a message and waits before clearing its page. `FFF0 FFFF` clears the speaker in two words; `FFF0 m FFFF` consumes three. An n-word speaker consumes n+3. The ID is a message ID, not a speaker dictionary index. No player-name expansion was found on this path.

FFFD waits without erasing the body; FFFB also clears it and resets first-glyph state. A new FFFB alone does not create another history entry: a new message needs its own ID and M entry. Replay stops at page commands, so text after an added break may be absent from history.

The first glyph sets the auto accumulator to 12 (08806B40..08806B98); consecutive 0D80 words remove reveal delay. Settings 08AEBA80+15F9/+15FA index the first byte of two-byte entries at 08930580 for delay/auto increment. Auto enable is +15FF. At 08815F10, advance can accept confirm 2000, held skip or read skip after at least two steps, subject to input and voice gates. Reveal input at 08815CA4 also checks setting +15FB and held mask 0200. Longer text can extend auto time. A read→unread transition can replay a valid voice when S+18B=0. FFF3/FFDA pass immediately for gate 0, require audio slots finished for 1, and otherwise block except for the FFDA override (08804B40).

FF4D saves style and skips its operand; FF4C skips itself without restoring style. FF90..FF8F omits a span in replay. No separate ruby baseline or phonetic lookup was established for these controls. Replay's different word counts, including FF68, are in [text-render.md](text-render.md#replay).

## Choices and conditions

FF5E/FF5F take three words including the command. After any window fade at step 255, 08806A70 resets capture and opens the list at label L. Neither command advances to p+3. At 0880E218 (`choice_build_text_rows`) each nonempty entry has `glyphs… FFFF condition destination`. One additional FFFF at the start of the next entry ends the list. For example, `0101 FFFF 0000 0007 0102 FFFF 0003 0000 0008 FFFF` always offers the first glyph leading to label 7 and offers the second leading to label 8 only if local flag 0 is set. The condition at 0880DEBC (`choice_check_condition`) is 0000 for unconditional, `0003 flag` for local set, `0004 flag` for local clear, or `0005 test` for a comparison. Destination is one label word. Unsupported types have no reliable skip length.

Keep 1..5 eligible entries on every branch and original ordinals 0..6. Filtering increments the ordinal even when rejecting an entry. The temporary list has eight records, but 0880E044 initializes only five display indices, shuffled for FF5E. Confirmation logs `(group,FFFF,8000 | ordinal)` and replaces PC with the selected label. [Choice text limits](text-render.md#speaker-and-caption-limits) apply to both drawn cells and raw words.

A **test** consists of `lhs op rhs (group lhs op rhs)* FFFF`. 0880F010 (`script_eval_branch_conditions`) sees the preceding opcode, block ID or 0005 at index 0. With k additional comparisons its out length is 6+4k words, result 5+4k on success and FFFF on failure. For FF55 this directly indexes the destination or advances by the out length. For FFDE/FFDD the evaluator starts at p+1 and the out length advances from p, so **no destination word** follows their test. For choice condition 5 the helper subtracts one from the skip count before the common destination step.

0880EF0C (`script_compare_u16`) compares unsigned halfwords with operators 0..5 meaning <, ≤, =, ≠, >, ≥. Only lhs gets decoded (0880EFCC (`script_read_condition_operand`), 0880B974 (`script_read_tagged_value`)). High nibble 1 queries category 7, 3 local flag, 4 nonzero stat test, 5 current H+12, 6 global flag, 7 stat, 8 register. Other values pass through. The low 12 bits supply the index. The first comparison joins the first specified group. Group 0 requires all, group 1 at least one when present. Other group indices fall outside the two-element arrays.

FFDE scans from the next record on failure. Matching FFDD remains for dispatch, matching FFDC or FFDB is consumed. FFDD with a previous success scans past matching FFDB. On its own failure it increments the scan pointer **before** the first comparison. FFDC leaves PC on matching FFDB. These are raw word scans (0880F1CC (`script_if`)..0880F494 (`script_end_if`)). Preserve block IDs, order and delimiters. The marks start at S+20 and the resume copy covers 32 bytes. No mark bounds check is evident.

Local and global flag helpers accept only index 0 in this build (0880A820 (`script_test_local_flag`)..0880A8C8 (`script_local_flag_list_step`), 0881A33C (`bitset_test_bounded`), 0881A8EC (`script_test_global_flag`)..0881A980 (`script_global_flag_list_step`)). All-flags tests have byte counters and pass an empty list. Stat IDs normally run 0..8 (088132EC (`script_valid_stat_index`), 0881ABB8 (`stat_index_valid`)). Keep higher tags intact. FF4E filter modes are 0 all, 1 nonzero, 2 zero; ranks 0..3 index the sorted result, 4 means last. The push/pop stack at H+7D4 holds 16 halfwords (0881A844 (`script_push_label`)/0881A884 (`script_pop_label`)).

## Opcode table

Dispatch evidence: fetch at 088052E0 indexes 089305A8 by unsigned `(word−FF07)` below F9. The recorded ELF table at file offset 12C668 has 249 relocated words relative to 08804000: 155 explicit commands, 94 default entries. FF4C/FF4D are handled in the default renderer. These counts describe dispatch, not valid glyph IDs.

Each operand occupies **one u16**, even `:b` (low byte used) and `:s` (signed s16). The opcode itself adds one word. A dash means no operands. L denotes a label index. Brackets around a field mean conditional presence, a numeric suffix in brackets repeats a field, and ellipses run to the indicated delimiter. Unused words still occupy space. Destinations replace PC on success. The address column gives the exact dispatch target and, where shown, the primary helper. FF4C/4D share the default entry.

**Total** counts words including the opcode. n counts items indicated in a variable list, k counts additional comparisons. **Tick** gives the ordinary completion path. Next fetches again immediately, yield returns control, and retrying a poll yields before completion. A return or branch in the effect column takes priority. A helper can change the shared continue byte. The default renderer copies S+0E to S+0C, including for FF4C/4D (08806BB8..08806C40).

The remaining default-path words are 0000..FF06, FF10..15, FF21..26, FF3A..3D, FF44..46, FF4B, FF50..54, FF56..5D, FF60..65, FF6B..6D, FF75..76, FF80..86, FF91..92, FF98..AA, FFC8..D8, FFE0 and FFE6..E7 (ranges abbreviate the repeated FF prefix). This does not guarantee valid font indices. Do not emit unknown words as padding.

| Word | Total | Tick | Operands in stream order | Effect | Entry → helper |
|---|---:|---|---|---|---|
| FFFF | 1 | return | — | End via 08804A60 (`script_finish_scenario`), return 2. In mode 2 with H+10 in 1..72 and not divisible by 8, request ID+1 and return 1 instead. | 0880531C → 08804A60 (`script_finish_scenario`) |
| FFFE | 1 | next | — | Reset column, increment row, normalize and step capture unless next word is FF90. | 08805418 → 08886A24 (`text_wrap_cursor`) |
| FFFD | 1 | yield | — | Wait for advance or forced tick. Finish without erasing the body. | 08805468 → 08804AE0 (`msg_finish_advance`) |
| FFFC | 1 | yield | — | Clear ordinary page if H+144 is zero. Always reset capture. | 088054AC |
| FFFB | 1 | yield | — | Wait like FFFD, then clear page, reset first-glyph state and capture. | 088054D8 → 08804AE0 (`msg_finish_advance`) |
| FFFA | 3 | yield | `arg sound` | Call 0893B848+8 with arg. Play sound 1..37 via 08829C78 (`sound_play_rotating_effect`). | 08805524 → 08829C78 (`sound_play_rotating_effect`) |
| FFF9 | 2 | next | `step` | Poll callback 8 via 088047A8 (`script_run_fade_command`) then 088048FC (`msg_fade_in_or_bypass`). | 08805570 → 088047A8 (`script_run_fade_command`) |
| FFF8 | 2 | next | `step` | Poll callback 9 then clear speaker. | 08805570 → 088047A8 (`script_run_fade_command`) |
| FFF7 | 2 | next | `unused` | Wait for 08890188 (`audio_transition_both_to_sentinel`)(1) to stop both channels, clear speaker. | 088055B8 |
| FFF6 | 2 | next | `step` | Poll callback 11 then 088048FC (`msg_fade_in_or_bypass`). | 08805570 → 088047A8 (`script_run_fade_command`) |
| FFF5 | 2 | next | `step` | Poll callback 12 then clear speaker. | 08805570 → 088047A8 (`script_run_fade_command`) |
| FFF4 | 2 | yield | `ticks` | Wait for scaled S+08 to exceed ticks or forced mode. Unlocked confirm presets ticks+1. Reset counter on completion. | 088055F0 → 088160B0 (`msg_scaled_step`) |
| FFF3 | 1 | yield | — | Wait on 08804B40 (`msg_voice_wait_ready`), reset voice state and clear page. | 08805668 → 08804B40 (`msg_voice_wait_ready`) |
| FFF2 | 1 | next | — | Restore configured auto and set S+0F. | 088056D8 → 08815B5C (`msg_restore_auto_mode`) |
| FFF1 | 1 | next | — | Clear S+0F. | 088056F8 |
| FFF0 | 2 or n+3 | yield | `m [speaker… FFFF]` | Start message, log ID, render inline speaker, save voice metadata. Omit bracketed field for m=FFFF. | 08805718 → 0880AB94 (`dialogue_render_label_slot`) |
| FFEF | 2 | mode | `scenario` | Restore auto. In nonzero mode request scenario via S+C76 and return 1. Otherwise advance. | 088058C8 |
| FFEE | 1 | next | — | Retry window fade in with step 16. | 08805958 → 08804944 (`msg_fade_in_step`) |
| FFED | 1 | next | — | Retry window fade out with step 16. | 08805984 → 088049D8 (`msg_fade_out_step`) |
| FFEC | 2 | yield | `id` | Unless forced or blocked by 0880B300 (`scenario_use_alternate_menu_params`) call 0888AC40 (`media_playback_init`)(id,flags,3,0). Flags 2008 hex except first ID 1 uses zero. Set S+17=1 and S+C5C=8 on that path. Media type uncertain. | 088059B0 |
| FFEB | 3 | next | `id L` | Jump if 08813310 (`script_stat_is_nonzero`) finds a nonzero stat. | 08805A4C → 08813784 (`script_branch_stat_nonzero`) |
| FFEA | 3 | next | `id L` | Jump if that test fails. | 08805A5C → 088137EC (`script_branch_stat_zero`) |
| FFE9 | 2 | yield | `unused` | Advance and yield. | 08805A6C |
| FFE8 | 1 | yield | — | Advance and yield. | 08805A80 |
| FFE5 | 3 | varies | `id delta:s` | Add to valid stat. First such command this tick can sound and yield on a nonzero change. | 08806164 → 08813924 (`script_add_stat`) |
| FFE4 | 4 | next | `id min L` | Jump if valid signed stat is at least unsigned min. | 08806184 → 08813A70 (`script_branch_stat_at_least`) |
| FFE3 | 4 | next | `id other L` | Jump if both valid and stat[id] >= stat[other]. | 08806194 → 08813B18 (`script_branch_stat_ge_stat`) |
| FFE2 | n+2 | next | `L… FFFF` | Random(100) modulo byte count selects label. Keep list nonempty and below 256. | 088061A4 → 08813BF0 (`script_random_jump`) |
| FFE1 | 3 | next | `id L` | Jump if valid low 12 bits equal byte H+AF. | 08806340 → 088136B4 (`script_branch_on_session_id`) |
| FFDF | 2 | yield | `ticks` | Increment S+C80 until greater than ticks or confirm. No local reset. | 08805A94 → 08813734 (`script_wait_counter_or_confirm`) |
| FFDE | 6+4k | next | `block test` | Record result at S+20+block. On failure scan for same-ID alternative or end. | 08806124 → 0880F1CC (`script_if`) |
| FFDD | 6+4k | next | `block test` | Skip taken branch chain or test this alternative. See scanner details. | 08806134 → 0880F2D8 (`script_else_if`) |
| FFDC | 2 | next | `block` | Scan to matching FFDB. | 08806144 → 0880F43C (`script_else`) |
| FFDB | 2 | next | `block` | Consume end marker. | 08806154 → 0880F494 (`script_end_if`) |
| FFDA | 1 | yield | — | Like FFF3 with confirm override. | 088056A0 → 08804B40 (`msg_voice_wait_ready`) |
| FFD9 | 2 | next | `mode` | Write H+FC only for 0..2. | 08805AA4 |
| FFC7 | 2 | next | `value:b` | Store S+C74. | 08805AD0 → 08809B8C (`script_set_fade_draw_mode`) |
| FFC6 | 2 | next | `step` | Add step to S+C6C until >=0, clamp to 0 (08809BA0 (`script_raise_level_to_zero`)). | 08805B0C → 08816120 (`msg_scale_transition_step`) |
| FFC5 | 2 | next | `step` | Clear speaker if S+C6C zero. Subtract step to −255 (08809BD4 (`script_lower_level_to_negative_limit`)). | 08805AF4 → 08804288 (`msg_clear_speaker`) |
| FFC4 | 2 | next | `step` | Subtract step from S+C6C to 0 (08809C10 (`script_lower_level_to_zero`)). | 08805B0C → 08816120 (`msg_scale_transition_step`) |
| FFC3 | 2 | next | `step` | Clear speaker if S+C6C zero. Add step to +255 (08809C44 (`script_raise_level_to_positive_limit`)). | 08805AF4 → 08804288 (`msg_clear_speaker`) |
| FFC2 | 5 | yield | `mode param id value:s` | Poll 08812A88 (`script_op_load_slot1`)(id,mode,param,value,forced), loading slot 1 and saving IDs. | 08805C4C → 08812A88 (`script_op_load_slot1`) |
| FFC1 | 1 | yield | — | Wait for state 2 timer if applicable, then reset via 088129C8 (`script_slot1_reset`). | 08805C8C → 08812C10 (`script_op_slot1_wait_reset`) |
| FFC0 | 2 | yield | `target:b` | Drive 08810F64 (`script_op_move_toward_target`) toward target until done. | 08805CB4 → 08810F64 (`script_op_move_toward_target`) |
| FFBF | 1 | yield | — | Wait for countdown, input callback or forced completion via 0881104C (`script_op_wait_countdown_or_input`). | 08805CE4 → 0881104C (`script_op_wait_countdown_or_input`) |
| FFBE | 2 | yield | `kind:b` | Apply kind to slots 1..6, level 1 if nonzero else 0. | 08805D0C → 0880449C (`dialogue_set_all_slot_kinds`) |
| FFBD | 1 | yield | — | Clear kinds and levels for slots 1..6. | 08805D34 → 0880449C (`dialogue_set_all_slot_kinds`) |
| FFBC | 3 | yield | `slot:b kind:b` | For slot <7 and kind <6 store H+C4+slot and apply. Request level 1 via 0881BE40 (`slot_set_alpha`) even outside guard. | 08805D58 |
| FFBB | 2 | yield | `slot:b` | Clear kind for slot <7 and request level 0. | 08805DCC |
| FFBA | 2 | yield | `mode` | Poll 08810378 (`scenario_set_shake_preset_step`) with table index mode+1. | 08805E28 → 08810378 (`scenario_set_shake_preset_step`) |
| FFB9 | 1 | yield | — | Wait down timer for modes 1 or 2 then reset. | 08805E54 → 088104B4 (`msg_wait_timer_tick`) |
| FFB8 | 4 | yield | `index:b arg:b value` | Poll 08957700[index] via 088095A0 (`screen_effect_start`) for index <3, otherwise complete. | 08805E7C → 088095A0 (`screen_effect_start`) |
| FFB7 | 1 | yield | — | Poll corresponding 08957718 callback with forced mode. | 08805EB4 → 08809644 (`screen_effect_step`) |
| FFB6 | 3 | next | `slot:b mode:b` | 0881E51C (`slot_set_anim_mode`) maps modes 0..4 to slot,7,8,9,14. Set mode and call 0881E4E4 (`slot_apply_anim`). | 08805EDC |
| FFB5 | 3 | next | `slot:b mode:b` | Set record byte +55 via 0881E644 (`slot_set_target_anim_mode`) for slot <7 except 1. | 08805F34 → 0881E644 (`slot_set_target_anim_mode`) |
| FFB4 | 3 | next | `slot:b flag:b` | Set flag and reset record pair via 0881E67C (`slot_set_speech_mode`), same slot guard. | 08805F60 → 0881E67C (`slot_set_speech_mode`) |
| FFB3 | 2 | next | `id:b` | Write 0896AC30+393 via 0881B2B0 (`slot_set_speaker`). | 08805F8C → 0881B2B0 (`slot_set_speaker`) |
| FFB2 | 3 | yield | `a:b b:b` | Reset effect counters, set S+1A0 to 4 and S+1C0/1C1 to a/b. | 08805FB0 → 0880BA60 (`script_op_effect_begin`) |
| FFB1 | 2 | yield | `force:b` | Wait for force, forced tick or S+1C2, then reset effect. | 08805FE0 → 0880BA9C (`script_op_effect_wait_end`) |
| FFB0 | 3 | yield | `step target:s` | Use low step byte if nonzero. Poll 0880ED38 (`scenario_step_noise_level`) toward target. Save full step and target at S+1BA/1B8. | 08806010 → 0880ED38 (`scenario_step_noise_level`) |
| FFAF | 5 | yield | `kind:b index:b x:b y:b` | Configure 0880F740 (`particles_setup`) from 08930A70[index] and x,y. Store kind and index. | 08806058 → 0880FA00 (`particles_start_preset`) |
| FFAE | 2 | yield | `mode:b` | Wait for 0880F9C0 (`particles_active`) in ordinary mode 0. Mode 2 fades by 16 before reset. | 08806094 → 0880FB0C (`particles_fade_out_step`) |
| FFAD | 3 | yield | `mode:b id:b` | 0880A1A4 (`scenario_start_grid_effect_step`) stores id, initializes level 0 or 255 for modes 0 or 2, otherwise polls 0880A3E0 (`scenario_step_grid_intensity`)(1). | 088060C8 → 0880A1A4 (`scenario_start_grid_effect_step`) |
| FFAC | 1 | yield | — | Wait for 0880A3E0 (`scenario_step_grid_intensity`)(0) or forced mode then zero state. | 088060FC → 0880A454 (`scenario_stop_grid_effect_step`) |
| FFAB | 1 | mode | — | In mode 2 wait for 08890188 (`audio_transition_both_to_sentinel`)(1), finish and return 2. Otherwise continue. | 08805B88 |
| FF97 | 13 | yield | `f0 f1 f2 id[8] param` | Select ID by three local flags weighted 4,2,1. Poll 0881E1D8 (`slot_prepare_and_show`)(1,id,param) unless forced. Save at H+64 and, if below 105, H+66. | 088061E4 → 08813EC8 (`script_select_by_three_flags`) |
| FF96 | 3 | yield | `slot threshold` | Wait while slot <3, threshold >= first 0882A788 (`audio_channel_get_time`) output and 0882A2F4 (`audio_channel_is_playing`) active. Slot 2 also needs S+18B nonzero. Units uncertain. | 088061D4 → 08813FC4 (`script_wait_audio_threshold`) |
| FF95 | 4 | next | `a b unused` | Store S+C7C and S+C7E. Consume third operand too. | 088061F4 → 08814074 (`script_store_parameter_pair`) |
| FF94 | 3 | yield | `width height` | Start a size run at current cell via 0880B164 (`dialogue_set_tile_run_size`). At origin clear and flush main surface. | 08806204 → 0880B164 (`dialogue_set_tile_run_size`) |
| FF93 | 3 | yield | `unused[2]` | Advance and yield. | 0880631C |
| FF90 | 2 | next | `break` | Set S+15. If 1 start new row. Enclosed text omitted in page replay. | 08806390 → 08814240 (`script_begin_replay_skip`) |
| FF8F | 1 | next | — | Clear S+15 and conditionally call 08807604 (`msg_step_alpha`). | 088063A0 → 088142C0 (`script_end_replay_skip`) |
| FF8E | 2 | yield | `id` | Remember ID and call 0882E9B4 (`group7_anim_configure`)(id,0x2008,0,0). | 088063C0 → 0881440C (`script_op_media_start`) |
| FF8D | 1 | yield | — | For remembered ID at S+C68 <5 wait for 0882F3E0 (`group7_anim_play_step`)(0)==1 and zero ID. | 088063D0 → 08814464 (`script_op_media_wait`) |
| FF8C | n+2 | yield | `text… FFFF` | Render sliding label, cap 7. Single 0000 disables it. | 08805898 → 088144D0 (`script_handle_label7`) |
| FF8B | 2 | next | `L` | Push explicit label up to depth 16. | 08806360 → 08814158 (`script_push_label_command`) |
| FF8A | 1 | next | — | Pop and jump unless result FFFF (includes empty). | 08806370 → 088141A0 (`script_pop_jump`) |
| FF89 | 1 | next | — | Pop without branching. | 08806380 → 08814200 (`script_discard_label`) |
| FF88 | 2 | next | `unused` | Advance and continue. | 088061C4 → 08813EA4 (`script_skip_two_words`) |
| FF87 | 2n+3 | next | `total (weight L)… FFFF` | Up to 16 pairs. Zero total uses sum. Jump at first cumulative u16 weight above draw, otherwise fall through. | 088061B4 → 08813CC4 (`script_weighted_jump`) |
| FF7F | 2 | next | `L` | Jump unconditionally. | 0880670C → 08804580 (`script_resolve_flag_branch`) |
| FF7E | 3 | next | `flag L` | Jump if global flag set. | 0880670C → 08804580 (`script_resolve_flag_branch`) |
| FF7D | 3 | next | `flag L` | Jump if local flag set. | 0880670C → 08804580 (`script_resolve_flag_branch`) |
| FF7C | 3 | next | `flag L` | Jump if global flag clear. | 0880670C → 08804580 (`script_resolve_flag_branch`) |
| FF7B | 3 | next | `flag L` | Jump if local flag clear. | 0880670C → 08804580 (`script_resolve_flag_branch`) |
| FF7A | n+3 | next | `L flag… FFFF` | Jump if all global flags set. | 0880670C → 08804580 (`script_resolve_flag_branch`) |
| FF79 | n+3 | next | `L flag… FFFF` | Jump if all local flags set. | 0880670C → 08804580 (`script_resolve_flag_branch`) |
| FF78 | 3 | next | `id:b L` | Jump if valid ID equals H+12. | 08806724 → 08813854 (`script_branch_current_id`) |
| FF77 | 3 | next | `id:b L` | Jump if current-ID test fails. | 08806734 → 088138BC (`script_branch_other_id`) |
| FF74 | 2 | next | `flag` | Set global flag. | 08806790 → 088046FC (`script_apply_flag_command`) |
| FF73 | 2 | next | `flag` | Set local flag. | 08806790 → 088046FC (`script_apply_flag_command`) |
| FF72 | 2 | next | `flag` | Clear global flag. | 08806790 → 088046FC (`script_apply_flag_command`) |
| FF71 | 2 | next | `flag` | Clear local flag. | 08806790 → 088046FC (`script_apply_flag_command`) |
| FF70 | 2 | next | `value:b` | Set S+0A. Effect on text uncertain. | 088067B0 |
| FF6F | 2 | next | `bank:b` | Set S+0B glyph colour bank. | 088067CC |
| FF6E | 2 | next | `ticks` | Wait for S+08 >= ticks. FFFF waits for advance or forced mode. Reset counter and delay. | 088067E8 |
| FF6A | 2 | yield | `id` | Resolve FFE0/FFF0 to H+A0/A2. Poll 0881305C (`script_transition_track_a_step`), store resolved ID at H+A0, also A2 if <10. | 08806860 → 08804BB0 (`script_resolve_track_a`) |
| FF69 | 3 | yield | `id mode:b` | Mode 0 resets cue flags and can call 08829A60 (`voice_play_channel3_cue`) for id <22 when allowed. | 088068B8 → 088130B4 (`script_op_play_cue`) |
| FF68 | 3 | yield | `id speaker:b` | Skip id >=0AC3 hex. Update selector, cap stored speaker at 13, poll voice callback and set S+184. | 088068F0 → 088043A8 (`script_set_state_and_advance`) |
| FF67 | 3 | yield | `id ignored:b` | Resolve FFE1/FFF1 to H+A4/A6. 08813250 (`script_transition_track_b_step`) maps nonzero to FFFF for playback. Cache resolved ID at A4 and zero also at A6. | 088069DC → 08804BF0 (`script_resolve_track_b`) |
| FF66 | 2 | yield | `id` | Play effect if id <38. | 08806A40 → 088132BC (`script_play_sound_effect`) |
| FF5F | 3 | menu | `L group` | Open ordered choice list. Selection replaces PC. | 08806A70 → 0880E218 (`choice_build_text_rows`) |
| FF5E | 3 | menu | `L group` | Shuffle five indices before building choice rows. | 08806A70 → 0880E218 (`choice_build_text_rows`) |
| FF55 | 6+4k | next | `test L` | Jump when expression true, else skip entire record. | 08806744 → 0880F010 (`script_eval_branch_conditions`) |
| FF4F | 1 | next | — | Set H+12 to 3. | 08806330 → 088140A8 (`script_set_current_id_three`) |
| FF4E | 6 | next | `filter id rank min:s L` | Rank qualifying stats via 0881342C (`script_test_stat_rank`) and jump on ID match. | 08806350 → 088140DC (`script_branch_stat_rank`) |
| FF4D | 2 | S+0E | `unused` | Save current style at S+41D and consume both words. | 08806B3C → 08806C34 |
| FF4C | 1 | S+0E | — | Skip without restoring style. | 08806B3C → 08806C14 |
| FF4A | 3 | next | `reg encoded` | Update register 0..7. Top two bits 0 assign, 1 add, 2 subtract, 3 no arithmetic. Clamp magnitude and result to 0..10000. | 088063B0 → 088143C0 (`script_register_command`) |
| FF49 | 4 or 5 | yield | `id a:b b:b [extra]` | Require id <105, a=1..128 and b<=60. On success call 0888D098 (`texture_select_group4`) and log. Only failure skips extra word. | 088063E0 → 08814884 (`script_cmd_image_load`) |
| FF48 | 1 | yield | — | Wait for 0888D038 (`texture_upload_selected_group4_step`) then set S+1E4. | 088063F0 → 08814930 (`script_cmd_image_wait_load`) |
| FF47 | 1 | yield | — | Set S+1E5 and wait for S+1E4 and S+1E6 to clear, then reset. | 08806400 → 0881497C (`script_op_image_wait_ready`) |
| FF43 | 2 | next | `id:b` | Write 0896AC30+3B9. | 08806410 → 088149D8 (`script_op_set_secondary_selector`) |
| FF42 | n+2 | next | `text… FFFF` | Build centered caption of up to 21 glyphs. | 088058A8 → 0881457C (`script_handle_boxed_label21`) |
| FF41 | 1 | yield | — | Step fade in, auto timer or advance, fade out, disable and advance. | 088058B8 → 08814684 (`script_wait_center_caption`) |
| FF40 | n+4 | next | `L expected id:b… FFFF` | First strictly greatest positive stat wins, default 255. Jump if expected wins. | 08806420 → 08814A24 (`script_branch_highest_stat`) |
| FF3F | 1 | yield | — | Zero H+140, poll 088095A0 (`screen_effect_start`)(2,0,0), save callback result at H+142. | 08806430 → 08814B3C (`script_op_start_wave_texture`) |
| FF3E | 3 | yield | `target speed` | Move H+140 toward target. Zero speed becomes 1, >=255 snaps. At target zero reset via 08809644 (`screen_effect_step`). | 08806440 → 08814BB4 (`script_op_fade_wave_texture`) |
| FF39 | 4 | yield | `id a:b b:b` | Initialize S+1EC..1F4 for id=0, a=1..128 and b<=60. Else reset. | 08806450 → 08814D7C (`script_op_image2_load`) |
| FF38 | 1 | yield | — | Set S+1F3, wait for S+1F2 and S+1F4 zero then reset. | 08806460 → 08814DFC (`script_op_image2_wait_ready`) |
| FF37 | 3 | yield | `value kind` | Kinds 1..4 select 3,4,6,254. Store low byte of value if 2 or nonzero kind and value !=FFFF. Kind >=5 resets. | 08806470 → 08814E58 (`script_op_ff37_select_kind`) |
| FF36 | 2 | yield | `mode:b` | Set stacked message mode. 1 initializes three slots, 3 begins exit, others disable. | 08806480 → 08814F30 (`script_set_message_stack_mode`) |
| FF35 | 1 | yield | — | Run stack entry or exit transition, advance once settled. | 08806490 → 0881500C (`script_step_message_stack`) |
| FF34 | 1 | yield | — | Reset seven IDs, flags and effects via 0880C5FC (`dialogue_reset_slots`). | 088064A0 → 0880C5FC (`dialogue_reset_slots`) |
| FF33 | 3 | yield | `slot:b id` | Resolve and prepare nonzero slot via 0880C68C (`script_op_slot_prepare`), retry until ready. | 088064BC → 0880C68C (`script_op_slot_prepare`) |
| FF32 | 3 | yield | `ignored:b ticks` | Apply scaled duration to active slots via 0880C814 (`script_op_slots_apply_duration`), retry until done. | 088064F0 → 0880C814 (`script_op_slots_apply_duration`) |
| FF31 | 2 | yield | `mask` | Build forward and reverse lists for bits 3..6. | 08806524 → 0880CA28 (`script_build_slot_lists`) |
| FF30 | 2 | yield | `mode` | Select S+1A0 and S+C7B preset via 0880CC28 (`script_op_select_effect_preset`). Mode 5 waits on 08810F64 (`script_op_move_toward_target`). | 08806544 → 0880CC28 (`script_op_select_effect_preset`) |
| FF2F | 1 | next | — | Set S+41C to bypass 088691DC (`snapshot_store_slot`) once at menu setup. | 0880656C → 08815154 (`script_suppress_next_choice_hook`) |
| FF2E | 1 | yield | — | Poll 088151A8 (`script_image2_upload_step`) for resource 7, clear S+43C area and invoke callback. | 0880657C → 08815228 (`script_op_image2_upload`) |
| FF2D | 1 | yield | — | Stagger nine levels by four ticks each, add 0.02 to 1 then clear speaker. | 0880658C → 0881526C (`script_op_stagger_in`) |
| FF2C | 1 | yield | — | Reverse staggered effect, clear state and invoke callback. | 0880659C → 08815388 (`script_op_stagger_out`) |
| FF2B | 2 | yield | `unused` | Advance and yield. | 088065AC → 088154B0 (`script_op_advance_yield_ff2b`) |
| FF2A | 1 | yield | — | Advance and yield. | 088065BC → 088154D0 (`script_op_advance_yield_ff2a`) |
| FF29 | 3 | next | `slot:b action:b` | Unless 08815C68 (`msg_is_fast_forward`), set action on slot. Values >=9 clear. | 088065CC → 088154F0 (`script_slot_action`) |
| FF28 | 3 | next | `id:b action:b` | Unless 08815C68 (`msg_is_fast_forward`), apply to last matching slot 3..6. | 088065DC → 08815550 (`script_action_by_id`) |
| FF27 | 1 | yield | — | Wait for action bytes at 0896AC30+1DA/25A/35A all >=9. | 088065EC → 088155B0 (`script_wait_actions`) |
| FF20 | 6 | next | `slot r:b g:b b:b time` | White selected slot, tint others among 1..6. | 088065FC → 088155F4 (`script_highlight_slot`) |
| FF1F | 5 | next | `slot relative:b x:s y:s` | Set or add slot position immediately. | 0880660C → 088156C0 (`script_set_slot_position`) |
| FF1E | 5 | next | `slot r:b g:b b:b` | Set slot RGB immediately. | 0880661C → 08815734 (`script_set_rgb_command`) |
| FF1D | 4 | next | `slot mode:b value:s` | Store mode and signed value via 0880CE60 (`script_slot_set_mode_value`). | 0880662C → 0881579C (`script_cmd_slots_set_mode`) |
| FF1C | 4 | next | `slot x:s y:s` | Store signed pair at S+9B0/9B2 + slot×0x68 via 0880CF38 (`script_slot_set_rgb`). | 0880663C → 088157F4 (`script_cmd_slots_set_rgb`) |
| FF1B | 4 | next | `slot x:s y:s` | Store signed pair at S+9B4/9B6 + slot×0x68 via 0880D018 (`script_slot_set_offset`). | 0880664C → 08815858 (`script_cmd_slots_set_offset`) |
| FF1A | 6 | next | `slot relative:b x:s y:s time` | Animate absolute or relative position. | 0880665C → 088158BC (`script_animate_slot_position`) |
| FF19 | 6 | next | `slot r:b g:b b:b time` | Set RGB and duration, set flag 0100 hex if timed. | 0880666C → 08815930 (`script_timed_rgb_command`) |
| FF18 | 5 | next | `slot mode:b delta:s time` | Target base+delta, start timer, set flag 40 hex. | 0880667C → 0881599C (`script_cmd_slots_start_move`) |
| FF17 | 7 | next | `slot x:s y:s dx:s dy:s time` | Set motion pairs and timers via 0880D3F0 (`script_slot_set_motion`). Axis tests use x or dx and x or dy. | 0880668C → 08815A04 (`script_set_slot_motion`) |
| FF16 | 2 | next | `slot` | Wait for slot flags to clear. | 0880669C → 08815A88 (`script_wait_slots_idle`) |
| FF0F | 1 | stall | — | Empty 088102EC (`unused_noop_g`). Yield at same PC. | 088066AC → 088102EC (`unused_noop_g`) |
| FF0E | variable | next | `label vector` | Jump via p[byte H+2D]. No sequential size established. | 088066BC → 088102F4 (`script_jump_by_session_index`) |
| FF0D | 1 | stall | — | Empty 0881034C (`unused_noop_h`). Yield at same PC. | 088066CC → 0881034C (`unused_noop_h`) |
| FF0C | 1 | yield | — | Advance and yield. | 088066DC |
| FF0B | 2 | yield | `unused` | Advance and yield. | 088066EC |
| FF0A | 2 | yield | `unused` | Advance and yield. | 088066EC |
| FF09 | 3 | yield | `unused[2]` | Advance and yield. | 088066FC |
| FF08 | 2 | yield | `unused` | Advance and yield. | 088066EC |
| FF07 | 2 | yield | `unused` | Advance and yield. | 088066EC |

## Callback and operand notes

* S+08 is a wrapping u16. FFF4 uses strict greater-than, so FFFF cannot complete by the ordinary comparison. FF6E uses greater-than-or-equal and reserves FFFF for advance. 088160B0 (`msg_scaled_step`) normally returns min(step,256), with read skip or the 08815C68 (`msg_is_fast_forward`) input test able to return 256. FFF4 and FF6E use a base step of one. FFDF uses its own 32-bit count.
* FF30 modes 1 and 2 enable 0881B858 (`slot_set_deferred_draw_mode`) and 0881C0D4 (`slots_set_force_image_refresh`) respectively and set (S+1A0,S+C7B) to (0,0). Mode 3 enables 0881B858 (`slot_set_deferred_draw_mode`) with (0,1). Modes 4, 5 and 6 set (3,5), (0,6) after 08810F64 (`script_op_move_toward_target`)(32,1), and (3,7). Other values disable both functions and clear the pair. FFBB/BC send level requests to the alternate bank via 0881BE40 (`slot_set_alpha`). A slot byte >=7 broadcasts the level to 1..6 even though the kind update is guarded.

* FFF5/6/8/9 index the function pointers at 0893B848 using four-byte entries. 08816120 (`msg_scale_transition_step`) returns the input step or an accelerated double capped at 256. Forced mode bypasses polling in 088047A8 (`script_run_fade_command`). FFF9 and FFF6 additionally gate on 0880C3CC (`msg_delayed_fade_in_step`) unless forced. FFC6..C3 index 089572C0 in descending opcode order. These callbacks clear S+C74 on reaching their endpoints. Forced mode bypasses the callbacks.
* FF66..6A call 088043A8 (`script_set_state_and_advance`) with continue=0 and the record size on success. Forced mode bypasses playback, while ID resolution and some state updates still run. FF67 actually passes the low byte of word 2 in a1 at 088069F0, ignored in 08804BF0 (`script_resolve_track_b`). FF68 uses 089572D0[0] = 08813138 (`msg_play_voice_relative`). That routine adds S+18C to a relative ID when the base is valid. 08813194 (`msg_play_voice_if_enabled`) checks the resulting ID, speaker <13 and audio settings before playing. A stored speaker of 13 can therefore silence a line. FF96 polls playback, whereas FFDA and FFF3 check the voice gate.
* For FF16..20 slot selectors see 0880CD80 (`script_resolve_slot_selector`). Untagged 1..6 address slots, 0 resolves invalid. A nonzero high nibble requests lookup by low byte with a slot-6 fallback, and bit 4000 can exchange 3 and 4 (3 maps to 4, other resolved nonzero values to 3). Literal FFFF broadcasts to 2..6 for FF17/18/1A..1D/1F and to 1..6 for FF19/1E and the FF16 idle test. FF20 uses FFFF as no selection. See 0880CEA8 (`script_slots_set_mode_value`)..0880D5B0 (`script_slots_idle`). Visual meanings of the parameter pairs and several non-text callbacks remain uncertain.
* FF37 reads kind from byte offset +4 at 08814E74 and value from +2 at 08814E8C. FF49 validates via 08814818 (`script_image_is_valid`). FF0E indexes from the opcode word itself (index 1 means first operand). Keep the original vector extent. No terminator is tested.
