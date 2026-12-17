typedef struct EffectUnit {s32 unk0;u8 pad4;u8 unk5;s8 unk6;u8 pad7[3];u16 unkA;} EffectUnit;
s32 board_card_target_tick(void *);
s32 board_set_tile_owner(u8, u8);
u8 board_tile_owner(u8);
s32 board_tile_price(u8);
s32 board_tile_level(u8, s32);
s32 board_set_tile_level(u8, s32, s32);
s32 board_adjust_tile_price(u8, s32);
s32 board_tile_info_set_filter(void *, u8);
s32 board_tile_picker_step(void *, u8, void *);
s32 board_round_event_set_enabled(s32, s32);
u8 card_use_target_timed_effect_tick(void *, u8, u8);
s32 card_apply_timed_effect_to_all(void *, u8, u8);
s32 card_use_pick_tile_with_effect_tick(void *, u8);
s32 board_player_set_cash(EffectUnit *, s32);
s32 board_player_relocate(EffectUnit *, u8);
s32 board_player_set_battle_points(EffectUnit *, u16);
s32 board_player_set_timed_effect(EffectUnit *, u8, u8);
s32 board_player_snap_to_tile(EffectUnit *);
EffectUnit *items_get_or_default(void *, u8);
s32 board_players_level_rank(void *, u8, u8);
s32 board_players_count_active(void *);
u8 board_players_next_active(void *, u8);
u8 func_088635E8(void *, u8);
typedef struct EffectState {u8 pad[0x46];u8 current;u8 pad47[0x11];s32 handle;u8 rest[0xE4];} EffectState;
extern EffectState board_scene_state;
extern s32 board_player_table;

static inline void set6(EffectUnit *p, u8 x) { p->unk6 = x; }

u8 card_use_apply_effect_tick(u8 *arg0) {
    EffectUnit *temp_17;
    EffectUnit *temp_18;
    EffectUnit *temp_21;
    u8 result;
    u8 cursor;
    u8 ret6;
    s32 scanIndex;
    s32 temp_18_2;
    s32 temp_21_2;
    s32 temp_22;
    s32 temp_2;
    s32 temp_2_2;
    s32 temp_2_3;
    s32 temp_2_4;
    s32 temp_2_5;
    s32 temp_2_6;
    s32 temp_2_7;
    s32 temp_2_8;
    s32 temp_2_9;
    s32 temp_4_2;
    s32 var_18;
    s32 var_5;
    u16 temp_19;
    u16 temp_4_3;
    u32 temp_6;
    u8 temp_16_2;
    u8 temp_16_3;
    u8 temp_16_4;
    u8 temp_16_5;
    u8 temp_20;
    u8 var_16_2;

    temp_20 = board_scene_state.current;
    temp_18 = items_get_or_default(&board_player_table, temp_20);
    temp_21 = items_get_or_default(&board_player_table, arg0[0x3]);
    switch (arg0[1]) {
        case 0:
            return card_use_target_timed_effect_tick(arg0, 0, 1);
        case 1:
            return card_use_target_timed_effect_tick(arg0, 1, 1);
        case 2:
            return card_use_target_timed_effect_tick(arg0, 2, 1);
        case 3:
            return card_use_target_timed_effect_tick(arg0, 3, 1);
        case 4:
            return card_use_target_timed_effect_tick(arg0, 4, 1);
        case 5:
            return card_use_target_timed_effect_tick(arg0, 5, 1);
        case 6:
            ret6 = 1;
            board_player_set_timed_effect(temp_18, 6, 1);
            return ret6;
        case 7:
            board_player_set_timed_effect(temp_18, 7, 1);
            return 1;
        case 8:
            return card_use_target_timed_effect_tick(arg0, 8, 5);
        case 9:
            return card_use_target_timed_effect_tick(arg0, 9, 5);
        case 10:
            board_player_set_timed_effect(temp_18, 0xA, 3);
            return 1;
        case 11:
            return card_use_target_timed_effect_tick(arg0, 0xC, 1);
        case 12:
            return card_use_target_timed_effect_tick(arg0, 0xB, 5);
        case 13:
            card_apply_timed_effect_to_all(arg0, 0xB, 5);
            return 1;
        case 14:
            card_apply_timed_effect_to_all(arg0, 6, 1);
            return 1;
        case 15:
            card_apply_timed_effect_to_all(arg0, 8, 3);
            return 1;
        case 16:
            card_apply_timed_effect_to_all(arg0, 9, 3);
            return 1;
        case 17:
            card_apply_timed_effect_to_all(arg0, 0xFF, 0);
            return 1;
        case 18:
            temp_2 = card_use_pick_tile_with_effect_tick(arg0, 6);
            result = (u8)temp_2;
            if (temp_2 == 1) {
                cursor = arg0[0xA];
                board_set_tile_level(cursor, 3, (board_tile_level(cursor, 3) + 1) & 0xFF);
            }
            return result;
        case 19:
            temp_2_2 = card_use_pick_tile_with_effect_tick(arg0, 6);
            result = (u8)temp_2_2;
            if (temp_2_2 == 1) {
                temp_16_2 = arg0[0xA];
                board_set_tile_level(temp_16_2, 3, (board_tile_level(temp_16_2, 3) + 3) & 0xFF);
            }
            return result;
        case 20:
            temp_2_3 = card_use_pick_tile_with_effect_tick(arg0, 1);
            result = (u8)temp_2_3;
            if (temp_2_3 == 1) {
                temp_16_3 = arg0[0xA];
                board_adjust_tile_price(temp_16_3, board_tile_price(temp_16_3));
            }
            return result;
        case 21:
            temp_2_4 = card_use_pick_tile_with_effect_tick(arg0, 1);
            result = (u8)temp_2_4;
            if (temp_2_4 == 1) {
                temp_16_4 = arg0[0xA];
                board_adjust_tile_price(temp_16_4, board_tile_price(temp_16_4) * 2);
            }
            return result;
        case 22:
            temp_2_5 = card_use_pick_tile_with_effect_tick(arg0, 1);
            result = (u8)temp_2_5;
            if (temp_2_5 == 1) {
                temp_16_5 = arg0[0xA];
                temp_4_2 = -board_tile_price(temp_16_5);
                board_adjust_tile_price(temp_16_5, (s32) (temp_4_2 + ((u32) (temp_4_2 >> 1) >> 0x1F)) >> 1);
            }
            return result;
        case 23:
            temp_2_6 = card_use_pick_tile_with_effect_tick(arg0, 5);
            result = (u8)temp_2_6;
            if (temp_2_6 == 1) {
                temp_21_2 = temp_18->unk0;
                board_player_set_cash(temp_18, temp_21_2 - board_tile_price(arg0[0xA]));
                temp_17 = items_get_or_default(&board_player_table, board_tile_owner(arg0[0xA]));
                temp_18_2 = temp_17->unk0;
                board_player_set_cash(temp_17, temp_18_2 + board_tile_price(arg0[0xA]));
                board_set_tile_owner(arg0[0xA], temp_20);
            }
            return result;
        case 24:
            board_player_set_cash(temp_18, temp_18->unk0 * 2);
            return 1;
        case 25:
            board_player_set_battle_points(temp_18, (temp_18->unkA * 2) & 0xFFFF);
            return 1;
        case 26:
            temp_2_7 = board_card_target_tick(arg0 + 3);
            if (temp_2_7 == 1) {
                temp_4_3 = temp_21->unkA;
                var_5 = (s32)temp_4_3 % 2;
                temp_6 = (u32) ((s32) temp_4_3 >> 1) >> 0x1F;
                board_player_set_battle_points(temp_21, (((s32) (temp_4_3 + temp_6) >> 1) + var_5) & 0xFFFF);
                return 1;
            }
            if (temp_2_7 == 2) {
                return 2;
            }
            break;
        case 27: {
            temp_19 = temp_18->unkA;
            cursor = 0xFF;
            temp_2 = 0;
            ret6 = 1;
loop_47:
            if (temp_2 < board_players_count_active(&board_player_table)) {
                cursor = board_players_next_active(&board_player_table, cursor);
                board_player_set_battle_points(items_get_or_default(&board_player_table, cursor), temp_19);
                temp_2 += 1;
                goto loop_47;
            }
            return ret6;
        }
        case 28: { u8 success;
            cursor = 0xFF;
            var_16_2 = 0;
            var_18 = 0x2710;
            scanIndex = 0;
            success = 1;
loop_51:
            if (scanIndex < board_players_count_active(&board_player_table)) {
                cursor = board_players_next_active(&board_player_table, cursor);
                if ((s32) items_get_or_default(&board_player_table, cursor)->unkA < var_18) {
                    var_18 = (s32) items_get_or_default(&board_player_table, cursor)->unkA;
                    var_16_2 = cursor;
                }
                else if (items_get_or_default(&board_player_table, cursor)->unkA == var_18) {
                    temp_22 = board_players_level_rank(&board_player_table, var_16_2, 1);
                    if (temp_22 < board_players_level_rank(&board_player_table, cursor, 1)) {
                        var_18 = (s32) items_get_or_default(&board_player_table, cursor)->unkA;
                        var_16_2 = cursor;
                    }
                }
                scanIndex += 1;
                goto loop_51;
            }
            board_player_set_battle_points(items_get_or_default(&board_player_table, var_16_2), 0x2710U);
            return success;
        }
        case 29: { u8 success;
            temp_16_2 = temp_18->unk5;
            cursor = 0xFF;
            scanIndex = 0;
            success = 1;
loop_61:
            if (scanIndex < board_players_count_active(&board_player_table)) {
                cursor = board_players_next_active(&board_player_table, cursor);
                board_player_relocate(items_get_or_default(&board_player_table, cursor), temp_16_2);
                if (cursor != arg0[0x2]) {
                    set6(items_get_or_default(&board_player_table, cursor), 255);
                }
                scanIndex += 1;
                goto loop_61;
            }
            return success;
        }
        case 30:
            board_tile_info_set_filter((u8 *)&board_scene_state + 0x11C, 1);
            temp_2_8 = board_tile_picker_step((u8 *)&board_scene_state + 0x114, 1, arg0 + 0xA);
            if (temp_2_8 != 1) {
                if (temp_2_8 == 2) {
                    return 2;
                }
                break;
            }
            return 1;
        case 31:
            board_player_relocate(temp_18, items_get_or_default(&board_player_table, func_088635E8(&board_player_table, temp_20))->unk5);
            board_player_snap_to_tile(temp_18);
            return 1;
        case 32:
            board_tile_info_set_filter((u8 *)&board_scene_state + 0x11C, 4);
            temp_2_9 = board_tile_picker_step((u8 *)&board_scene_state + 0x114, 1, arg0 + 0xA);
            if (temp_2_9 != 1) {
                if (temp_2_9 == 2) {
                    return 2;
                }
                break;
            }
            return 1;
        case 33:
            if (board_round_event_set_enabled(board_scene_state.handle, 1) != 0) {
                return 4;
            }
            break;
        }
    return 0;
}
