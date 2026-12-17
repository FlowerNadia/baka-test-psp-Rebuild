typedef struct Rec2 {s32 unk0;u8 unk4,unk5,unk6,unk7,unk8,unk9;u16 unkA;u8 unkC;u8 padD[3];s32 unk10;f32 unk14,unk18;s32 unk1C,unk20,unk24;} Rec2;
typedef struct St2 {u8 unk0,unk1,unk2,unk3,unk4,unk5;s16 unk6;s32 unk8,unkC,unk10;} St2;
typedef struct Glob2 {u8 p0[0x1B];u8 unk1B;u8 p1c[6];u8 unk22;u8 p23[8];u8 unk2B;u8 p2c[2];u8 unk2E;u8 p2f[0x17];u8 unk46;u8 p47[3];u8 unk4A;u8 p4b[0x31];s32 unk7C;u8 p80[8];St2 state;u8 p9c[0x28];s32 unkC4,unkC8;u8 pcc[0x64];s32 unk130;} Glob2;
extern Glob2 board_scene_state;
extern u8 board_player_table[208];
extern Rec2 *items_get_or_default(void*,u8);
extern u8 board_tile_owner(u8),exam_get_next_subject(s32),battle_update(void);
extern s32 audio_channel_is_idle(s32),board_motion_step(void*),exam_tick_with_fast_forward(s32),exam_get_score(s32),board_tile_fee(u8),board_tile_level_total(u8),board_tile_picker_step(void*,s32,void*),board_sale_menu_step(void),board_fee_reaction_id(u8,s32),board_opponent_tile_choice_tick(void),board_finish_voice_if_ready(void),board_camera_pan_tick(void),board_current_player_is_cpu(void),board_cpu_get_sale_tile(void),board_event_overlay_tick(void),text_block_dialog_tick(s32),board_reaction_try_begin(s32,s32,s32),board_dialogue_tick(void),board_player_count_owned_tiles(Rec2*),board_player_sum_tile_levels(Rec2*),board_info_panel_step_alpha(s32,s32),board_sidebar_step(s32,s32),libc_abs_s32(s32);
extern void sound_play_rotating_effect(s32),exam_begin(s32,u8,u8,s32),board_set_tile_owner(u8,u8),board_buy_out_tile(u8,u8),board_pay_tile_fee(u8,u8),board_tile_info_set_filter(void*,s32),board_reset_tile_picker(void*),board_reset_sale_menu(void),board_set_cpu_sale_target(s32),board_build_action_prompt(void),board_play_voice_unless_skipping(s32,s32),board_camera_pan_to(s32,s16,s16),board_camera_pan_to_player(Rec2*),board_cpu_prepare_sale_choice(u8,s32),board_event_overlay_clear(void),board_event_overlay_begin(s32,s32,s32),text_block_init(s32,s32,s32,s32,s32,s32),text_block_set_dialog_mode(s32,s32),text_block_set_centered(s32,s32),text_block_append_string(s32,s32,s32,s32,s32),text_block_build_texture(s32),board_dialogue_teardown(void),battle_init(u8,u8),board_player_set_cash(Rec2*,s32),board_player_update_flags(Rec2*,s32,s32),board_player_set_visual_state(Rec2*,s32),board_player_set_battle_points(Rec2*,s32),board_info_panel_set_visible(s32,s32);
s32 board_opponent_tile_tick(void) {
    u8 sp;
 Glob2 *g=&board_scene_state;
 u8 index;
 St2 *st=(index=g->unk46,&g->state);
 u8 *table=board_player_table;
 Rec2 copy;
    f32 sp18;
    f32 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    Rec2 *temp_18_2;
    Rec2 *temp_2;
    Rec2 *temp_2_3;
    Rec2 *temp_4;
    s32 temp_4_4;
    s32 temp_16;
    s32 temp_16_3;
    s32 temp_18;
    s32 temp_2_2;
    s32 temp_4_3;
    s32 var_16;
    s32 var_2;
    u16 temp_19;
    u16 temp_4_2;
    u8 temp_16_2;
    void *id20;
    void *id21;
    u8 var_4;
    u8 var_4_2;
    u8 var_4_3;

    temp_2 = items_get_or_default(table, index);
    temp_4 = items_get_or_default(table, board_tile_owner(temp_2->unk5));
    id20 = (void*)(temp_2->unk9);
    id21 = (void*)(temp_4->unk9);
    switch (st->unk0) {                /* switch 1 */
    case 0:                                         /* switch 1 */
        if (temp_2->unkC == 0xA) {
            st->unk8 = 0;
        } else {
            board_play_voice_unless_skipping(0x21, ((s32)id20));
            st->unk8 = board_tile_fee(temp_2->unk5);
        }
        st->unk0 = 1;
        st->unk5 = board_tile_owner(temp_2->unk5);
        goto done;
    case 1:                                         /* switch 1 */
        if (st->unk8 > 0) {
            board_event_overlay_begin(0xB, st->unk8 & 0xFF, 0);
            st->unk0 = 2;
        } else {
            board_build_action_prompt();
            st->unk1 = 1;
            st->unk0 = 6;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 2:                                         /* switch 1 */
        if (board_event_overlay_tick() != 0) {
            st->unk0 = 3;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 3:                                         /* switch 1 */
        if (board_finish_voice_if_ready() != 0) {
            temp_2_2 = board_fee_reaction_id(g->unk46, st->unk8);
            if (temp_2_2 != 0xFF) {
                if (board_reaction_try_begin(((s32)id20), temp_2_2, board_current_player_is_cpu()) != 0) {
                    g->unk1B = 1;
                    st->unk4 = 1;
                    st->unk0 = 4;
                }
            } else {
                st->unk0 = 5;
            }
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 4:                                         /* switch 1 */
        if (board_dialogue_tick() != 0) {
            board_dialogue_teardown();
            st->unk4 = 0;
            st->unk0 = 5;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 5:                                         /* switch 1 */
        board_pay_tile_fee(temp_2->unk5, g->unk46);
        if (temp_2->unk0 < 0) {
            board_info_panel_set_visible(g->unk7C, 0);
            st->unk0 = 0x15;
        } else {
            board_build_action_prompt();
            st->unk1 = 1;
            st->unk0 = 6;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 6:                                         /* switch 1 */
        if (board_opponent_tile_choice_tick() != 0) {
            if(st->unk2==0) {board_play_voice_unless_skipping(0x22,temp_2->unk9);st->unk0=8;}
            else if(st->unk2==1) st->unk0=10;
            else if(st->unk2==2) st->unk0=28;
            else if(st->unk2==0xF0) {board_reset_tile_picker(&g->pcc[0x48]);g->unk22=2;st->unk1=0;st->unk0=7;}
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 7:                                         /* switch 1 */
        board_tile_info_set_filter(&g->pcc[0x50], 7);
        if (board_tile_picker_step(&g->pcc[0x48], 0, &sp) != 0) {
            g->unk22 = 0;
            board_build_action_prompt();
            st->unk2 = 0;
            st->unk1 = 1;
            st->unk0 = 6;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 8:                                         /* switch 1 */
        st->unk1 = 0;
        board_info_panel_set_visible(g->unk7C, 0);
        sound_play_rotating_effect(0x1D);
        board_event_overlay_begin(7, 0, 0);
        st->unk0 = 9;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 9:                                         /* switch 1 */
        if (board_event_overlay_tick() != 0) {
            board_info_panel_set_visible(g->unk7C, 1);
            board_buy_out_tile(temp_2->unk5, g->unk46);
            st->unk0 = 0x1C;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 10:                                        /* switch 1 */
        temp_16 = board_player_sum_tile_levels(temp_2);
        st->unk10 = temp_16 + board_tile_level_total(temp_2->unk5);
        st->unk1 = 0;
        st->unk0 = 0xB;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 11:                                        /* switch 1 */
        temp_18 = board_info_panel_step_alpha(g->unk7C, 0) & 0xFF;
        if (((temp_18 + board_sidebar_step(g->unkC8, 0)) & 0xFF) >= 2) {
            if (board_reaction_try_begin(((s32)id20), (((s32)id21) + 9) & 0xFF, board_current_player_is_cpu()) != 0) {
 st->unk0=0xC;
            } else {
                board_play_voice_unless_skipping(0x23, temp_2->unk9);
                battle_init(g->unk46, st->unk5);
                st->unk0 = 0xD;
            }
            g->unk1B = 1;
            board_event_overlay_begin(7, 0, 0);
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 12:                                        /* switch 1 */
        if (board_dialogue_tick() != 0) {
            board_dialogue_teardown();
            battle_init(g->unk46, st->unk5);
            st->unk0 = 0xD;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 13:                                        /* switch 1 */
        st->unk3 = battle_update();
        if (st->unk3 != 0) {
            st->unk0 = 0xE;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 14:                                        /* switch 1 */
        var_16 = 0;
        if (st->unk3==1) {            /* switch 3; irregular */
            var_2 = board_reaction_try_begin(((s32)id20), (((s32)id21) + 0x12) & 0xFF, board_current_player_is_cpu());
            var_16 = var_2;
        } else if(st->unk3==2) {
            board_play_voice_unless_skipping(0x43, ((s32)id21));
        } else if(st->unk3==3) {
            temp_4_2 = temp_4->unkA;
            temp_19 = temp_2->unkA;
            if ((((s32)id20) == 3) || (((s32)id20) == 7)) {
                if ((s32) temp_4_2 < (s32) temp_19) {
                    id20 = (void*)(board_reaction_try_begin(((s32)id20), 0x1B, board_current_player_is_cpu()));
                } else {
                    id20 = (void*)(board_reaction_try_begin(((s32)id21), 0x1B, board_current_player_is_cpu()));
                }
                var_16 = ((s32)id20);
            } else {
                temp_4_3 = (s32) temp_19 < (s32) temp_4_2;
                if ((((s32)id21) == 3) || (((s32)id21) == 7)) {
                    if (temp_4_3 != 0) {
                        id21 = (void*)(board_reaction_try_begin(((s32)id21), 0x1B, board_current_player_is_cpu()));
                    } else {
                        id21 = (void*)(board_reaction_try_begin(((s32)id20), 0x1B, board_current_player_is_cpu()));
                    }
                    var_16 = ((s32)id21);
                } else {
                    if (temp_4_3 != 0) {
                        var_2 = board_reaction_try_begin(((s32)id20), 0x1B, board_current_player_is_cpu());
                    } else {
                        var_2 = board_reaction_try_begin(((s32)id21), 0x1B, board_current_player_is_cpu());
                    }
                    var_16 = var_2;
                }
            }
        }
        var_4_2 = 0x11;
        if (var_16 != 0) {
            var_4_2 = 0xF;
        }
        st->unk0 = var_4_2;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 15:                                        /* switch 1 */
        if (board_dialogue_tick() != 0) {
            board_dialogue_teardown();
            st->unk0 = 0x11;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 17:                                        /* switch 1 */
        if (board_finish_voice_if_ready() != 0) {
            if (st->unk3 == 1) {
                sound_play_rotating_effect(0x1D);
                board_play_voice_unless_skipping(0x40, temp_2->unk9);
                st->unk0 = 0x10;
            } else if (st->unk3 == 2) {
                st->unk0 = 0x12;
                board_camera_pan_to(0x1E, (s16) (s32) temp_2->unk14, (s16) (s32) temp_2->unk18);
            } else {
                st->unk0 = 0x1C;
            }
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 16:                                        /* switch 1 */
        if (board_event_overlay_tick() != 0) {
            board_set_tile_owner(temp_2->unk5, g->unk46);
            if (st->unk3 == 1) {
                temp_2_3 = items_get_or_default(table, st->unk5);
                copy=*temp_2_3;
                board_camera_pan_to(0x1E,(s16)(s32)copy.unk14,(s16)(s32)copy.unk18);
            }
            st->unk0 = 0x12;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 18:                                        /* switch 1 */
        if (board_motion_step(&g->p9c[0xC]) != 0) {
            if (st->unk3 == 1) {
                exam_begin(g->unkC4, st->unk5, g->unk4A, 1);
                g->unk2B = st->unk5;
            } else {
                exam_begin(g->unkC4, g->unk46, g->unk4A, 1);
                g->unk2B = g->unk46;
            }
            st->unk0 = 0x13;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 19:                                        /* switch 1 */
        temp_4_4 = st->unk6 + 1;
        st->unk6 = temp_4_4;
        if ((s16)temp_4_4 >= 0x3C) {
            st->unk6 = 0;
            st->unk0 = 0x14;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 20:                                        /* switch 1 */
        if (exam_tick_with_fast_forward(g->unkC4) != 0) {
            temp_18_2 = items_get_or_default(table, st->unk5);
            if (st->unk3 == 1) {
                board_player_set_battle_points(temp_18_2, exam_get_score(g->unkC4) & 0xFFFF);
                board_player_update_flags(temp_18_2, 2, 1);
                board_player_set_visual_state(temp_18_2, 7);
            } else {
                board_player_set_battle_points(temp_2, exam_get_score(g->unkC4) & 0xFFFF);
                board_player_update_flags(temp_2, 2, 1);
                board_player_set_visual_state(temp_2, 7);
            }
            g->unk4A = exam_get_next_subject(g->unkC4);
            st->unk0 = 0x1C;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 21:                                        /* switch 1 */
        if (board_player_count_owned_tiles(temp_2) > 0) {
            board_reset_sale_menu();
            if (temp_2->unk8 == 1) {
                temp_16_2 = g->unk46;
                board_cpu_prepare_sale_choice(temp_16_2, libc_abs_s32(temp_2->unk0));
                board_set_cpu_sale_target(board_cpu_get_sale_tile());
            }
            st->unk0 = 0x16;
        } else {
            st->unk0 = 0x18;
            board_player_set_cash(temp_2, 0);
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 22:                                        /* switch 1 */
        if (board_sale_menu_step() != 0) {
            if (temp_2->unk0 < 0) {
                st->unk0 = 0x15;
            } else {
                board_camera_pan_to_player(temp_2);
                st->unk0 = 0x17;
            }
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 23:                                        /* switch 1 */
        if (board_camera_pan_tick() != 0) {
            board_build_action_prompt();
            st->unk1 = 1;
            st->unk0 = 6;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 24:                                        /* switch 1 */
        var_16=1;
        text_block_init(g->unk130, 1, 0x12, 0, 0, 0x3D);
        text_block_append_string(g->unk130, 0, 0x35, 0, 0);
        text_block_build_texture(g->unk130);
        text_block_set_centered(g->unk130, 1);
        text_block_set_dialog_mode(g->unk130, 1);
        g->unk2E = var_16;
        st->unk0 = 0x19;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 25:                                        /* switch 1 */
        if (text_block_dialog_tick(g->unk130) != 0) {
            g->unk2E = 0;
            board_event_overlay_begin(0, 0, 0);
            st->unk0 = 0x1A;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 26:                                        /* switch 1 */
        if (board_event_overlay_tick() != 0) {
            st->unk0 = 0x1B;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 27:                                        /* switch 1 */
        board_event_overlay_clear();
        board_reset_sale_menu();
        board_player_update_flags(temp_2, 1, 0);
        st->unk0 = 0x1C;
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    case 28:                                        /* switch 1 */
        temp_16_3 = board_info_panel_step_alpha(g->unk7C, 1) & 0xFF;
        if (((temp_16_3 + board_sidebar_step(g->unkC8, 1)) & 0xFF) >= 2) {
            st->unk0 = 0x1D;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    default:                                        /* switch 1 */
        if (audio_channel_is_idle(2) != 0) {
            board_info_panel_set_visible(g->unk7C, 1);
            st->unk0 = 0;
            return 1;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        goto done;
    }
done: return 0;
}
