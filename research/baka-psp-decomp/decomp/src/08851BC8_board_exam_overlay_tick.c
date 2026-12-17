typedef struct {u8 unk0,unk1,unk2,unk3,unk4,unk5; s16 unk6,unk8; u8 unkA,unkB; f32 unkC,unk10,unk14;} State;
typedef struct {u8 pad[0x22];u8 unk22;u8 p23[0x23];u8 unk46;u8 p47[3];u8 unk4A;u8 p4b[0x31];s32 unk7C;u8 p80[0x44];s32 unkC4;u8 tail[0x78];} Global;
typedef struct {u8 p[5];u8 unk5;u8 p6[2];u8 unk8,unk9;} Record;
typedef struct {s32 (*fn[14])(s32);} Input;
typedef struct {u8 p[0x48];s32 (*unk48)(void*,s32,s32);s32 (*unk4C)(void*,s32,s32);} Callback;
extern State board_exam_overlay_state; extern Global board_scene_state; extern u8 board_player_table[208];extern u8 board_event_overlay_state[8];extern Input pad_api;extern Callback D_0893C00C;
extern void voice_play_group_for_character(s32,u8),sound_play_rotating_effect(s32),board_tile_info_set_filter(void*,s32),board_reset_tile_picker(void*),board_exam_overlay_start_exam(void),board_build_exam_prompt(void),board_player_set_visual_state(void*,s32),board_player_set_battle_points(void*,s32),board_info_panel_set_visible(s32,s32);
extern s32 audio_channel_is_idle(s32),exam_tick_with_fast_forward(s32),exam_get_score(s32),board_tile_picker_step(void*,s32,void*),board_cpu_exam_choice_tick(void*);
extern s8 exam_get_next_subject(s32),board_tile_id(u8);extern Record* items_get_or_default(void*,u8);
s32 board_exam_overlay_tick(void) {
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    s32 temp_4;
    s32 temp_4_2;
    s32 temp_4_3;
    s32 temp_18;
    s32 temp_2;
    s32 var_16;
    s32 var_20;
    s32 var_20_2;
    s32 var_4;
    u8 temp_5;
    u8 temp_5_2;
    u8 temp_5_3;
    u8 var_4_2;
    u8 var_4_3;
    u8 var_4_4;
    State *st;
 s32 input_dummy;
 Record *temp_19,*recordResult;
 u8 sp;
 Global *g=&board_scene_state;

    recordResult = items_get_or_default(&board_player_table, g->unk46);
    st=&board_exam_overlay_state;
    temp_18 = pad_api.fn[4](0);
    temp_19=recordResult;
    sp=0;
    var_20 = 0;
    {
        switch (st->unk1) {
        case 0:
            board_build_exam_prompt();
            board_player_set_visual_state(temp_19, 0);
            st->unk4 = 1;
            st->unk8 = 0;
            st->unk3 = board_tile_id(temp_19->unk5);
            voice_play_group_for_character(0x28, temp_19->unk9);
            st->unkA = 1;
            board_event_overlay_state[1] = 1;
            sound_play_rotating_effect(0xD);
            st->unk1 = 1U;
            break;
        case 1:
            temp_f13 = st->unk14 + 0.2f;
            st->unk14 = temp_f13;
            if (!(temp_f13 < 6.2831855f)) {
                st->unk14 = 6.2831855f;
                var_20 = 1;
            }
            var_20_2 = (var_20 + D_0893C00C.unk48(&st->unk8, 8, 0xFF)) & 0xFF;
            temp_f12 = st->unkC + 0.07f;
            st->unkC = temp_f12;
            if (!(temp_f12 < 1.0f)) {
                st->unkC = 1.0f;
                var_20_2 = (var_20_2 + 1) & 0xFF;
            }
            if (var_20_2 >= 3) {
                st->unkA = 0;
                st->unkB = 1;
                st->unk14 = 0.0f;
                st->unk1 = 2U;
            }
            break;
        case 2:
            temp_4=st->unk6+1;st->unk6=temp_4;
            if ((s16)temp_4 >= 0x50) {
                st->unk6 = 0;
                st->unk1 = 3U;
            }
            break;
        case 3:
            var_16 = D_0893C00C.unk4C(&st->unk8, 8, 0) & 0xFF;
            temp_f13_2 = st->unk10 + 0.07f;
            st->unk10 = temp_f13_2;
            if (!(temp_f13_2 < 1.0f)) {
                st->unk10 = 1.0f;
                var_16 = (var_16 + 1) & 0xFF;
            }
            if (audio_channel_is_idle(2) != 0) goto increment;
 if ((temp_18 & 0x2000) != 0) { increment: var_16=(var_16+1)&255; }
            if (var_16 >= 3) {
                st->unk0 = 1;
                st->unk4 = 0;
                st->unk1 = 4U;
            }
            break;
        case 4:
            var_4_2 = 7;
            if (temp_19->unk8 == 1) {
                var_4_2 = 5;
            }
            st->unk1 = var_4_2;
            board_info_panel_set_visible(g->unk7C, 1);
            break;
        case 5:
            temp_2 = board_cpu_exam_choice_tick(temp_19);
            if (temp_2 == 1) {
                st->unk5 = 0U;
                st->unk1 = 6U;
            } else if (temp_2 == 2) {
                sound_play_rotating_effect(2);
                st->unk5 = 1U;
                st->unk1 = 6U;
            }
            break;
        case 6:
            temp_4_2=st->unk6+1;st->unk6=temp_4_2;
            if ((s16)temp_4_2 >= 0x28) {
                st->unk6 = 0;
                if (st->unk5 == 0) {
                    board_exam_overlay_start_exam();
                    st->unk1 = 9;
                } else {
                    st->unk1 = 0xB;
                }
                st->unk0 = 0;
                sound_play_rotating_effect(0);
            }
            break;
        case 7:
            if (board_event_overlay_state[3] == 0) {
                if (temp_18 & 0x2000) {
                    if (st->unk5 == 0) {
                        st->unk4 = 0;
                        board_exam_overlay_start_exam();
                        st->unk1 = 9;
                    } else {st->unk1=0xB;}
                    sound_play_rotating_effect(0);
                    st->unk0 = 0;
                } else if (temp_18 & 0x10) {
                    temp_5_2 = st->unk5 == 0;
                    st->unk5 = temp_5_2;
                    sound_play_rotating_effect(2);
                } else if (temp_18 & 0x40) {
                    temp_5_3 = st->unk5 == 0;
                    st->unk5 = temp_5_3;
                    sound_play_rotating_effect(2);
                } else if (temp_18 & 0x1000) {
                    sound_play_rotating_effect(0);
                    board_reset_tile_picker((u8*)g + 0x114);
                    board_tile_info_set_filter((u8*)g + 0x11C, 7);
                    g->unk22 = 2;
                    st->unk0 = 0;
                    st->unk1 = 8U;
                } else if ((temp_18 & 0x4000) && (st->unk5 == 0)) {
                    sound_play_rotating_effect(1);
                    st->unk5 = 1U;
                }
                board_event_overlay_state[3] = 1U;
            }
            break;
        case 8:
            if (board_tile_picker_step((u8*)g + 0x114, 0, &sp) != 0) {
                board_build_exam_prompt();
                g->unk22 = 0;
                st->unk1 = 7U;
                st->unk0 = 1;
            }
            break;
        case 9:
            if (exam_tick_with_fast_forward(g->unkC4) != 0) {
                st->unk1 = 0xBU;
                board_player_set_battle_points(temp_19, exam_get_score(g->unkC4) & 0xFFFF);
                g->unk4A = exam_get_next_subject(g->unkC4);
            }
            break;
        case 10:
            temp_4_3=st->unk6+1;st->unk6=temp_4_3;
            if ((s16)temp_4_3 >= 0x3C) {
                st->unk6 = 0;
                st->unk1 = 0xBU;
            }
            break;
        default:
    board_player_set_visual_state(temp_19, 0);
    st->unk1 = 0U;
    return 1;
        }
        return 0;
    }
}
