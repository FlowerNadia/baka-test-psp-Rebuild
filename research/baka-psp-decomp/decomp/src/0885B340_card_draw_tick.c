typedef struct {
    u8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 timer;
    u8 pad6[0x55E];
    u8 unk564;
    u8 unk565;
    u8 unk566;
    u8 unk567;
    u8 unk568;
    u8 unk569;
    u8 unk56A;
    u8 unk56B;
    u8 unk56C;
    u8 unk56D;
    u8 unk56E;
    u8 unk56F;
    u8 unk570;
    u8 unk571;
    u8 pad572[2];
    f32 angle;
    u8 unk578[4];
} Obj5B340;

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    u8 pad4[5];
    u8 unk9;
} SubObj;

typedef struct {
    u8 pad0[0xC];
    u32 (*unkC)(s32);
    u8 pad10[4];
    s32 (*unk14)(s32);
} TableBC80;

typedef struct {
    u8 pad0[0x30];
    s32 (*unk30)(f32 *, f32, f32);
    u8 pad34[0x14];
    s32 (*unk48)(void *, s32, s32);
    s32 (*unk4C)(void *, s32, s32);
} TableC00C;

typedef struct {
    u8 pad0[0x46];
    u8 unk46;
    u8 pad47[0x35];
    void *unk7C;
    u8 pad80[0xAC];
    void *unk12C;
} GlobalF040;

extern TableBC80 pad_api;
extern TableC00C D_0893C00C;
extern GlobalF040 board_scene_state;
extern u8 board_player_table[];

extern void sound_play_rotating_effect(s32);
extern SubObj *board_get_turn_info(void);
extern s32 board_current_player_is_cpu(void);
extern SubObj *board_get_card_record(u8);
extern void card_use_begin(void *, u8, u8);
extern s32 card_use_tick(void *);
extern u8 card_draw_pick_weighted_id(Obj5B340 *);
extern void card_draw_begin(Obj5B340 *, u8);
extern s32 card_info_prepare_tick(Obj5B340 *, u8);
extern s32 board_reaction_try_begin(u8, s32, s32);
extern s32 board_dialogue_tick(void);
extern void board_dialogue_teardown(void);
extern SubObj *items_get_or_default(void *, u8);
extern void board_info_panel_set_visible(void *, s32);
extern void choice_items_init_wave(void *, s32, s32, s32, s32);
extern s32 wave_items_step(void *, s32);

u8 card_draw_tick(Obj5B340 *obj, u8 arg1) {
    u32 pad = pad_api.unkC(0);

    switch (obj->state) {
        case 0:
            card_draw_begin(obj, arg1);
            choice_items_init_wave(&obj->unk578, 7, 4, 0, 0);
            obj->unk56C = 1;
            obj->unk2 = card_draw_pick_weighted_id(obj);
            board_info_panel_set_visible(board_scene_state.unk7C, 0);
            obj->state = 1;
            break;

        case 1:
            if (card_info_prepare_tick(obj, obj->unk2)) {
                obj->unk564 = 1;
                sound_play_rotating_effect(0x11);
                obj->state = 2;
            }
            break;

        case 2:
            if ((obj->angle += 0.5f) >= 6.2831855f) {
                obj->angle -= 6.2831855f;
            }
            if (D_0893C00C.unk48(&obj->unk56A, 4, 0x80)) {
                obj->state = 3;
                if (board_get_card_record(obj->unk2)->unk2 == 1) {
                    obj->unk570 = 1;
                }
            }
            break;

        case 3:
            if (D_0893C00C.unk30(&obj->angle, 6.2831855f, 0.01f)) {
                obj->unk56D = 1;
                obj->unk56C = 0;
                if (board_get_card_record(obj->unk2)->unk2 == 0) {
                    obj->unk571 = 1;
                }
                obj->state = 4;
            }
            wave_items_step(&obj->unk578, 0);
            break;

        case 4: {
            u8 done = D_0893C00C.unk48(&obj->unk568, 9, 0x5A);
            done += D_0893C00C.unk48(&obj->unk56E, 8, 0x5E);
            if (board_get_card_record(obj->unk2)->unk2 == 1) {
                done += wave_items_step(&obj->unk578, 0);
            } else {
                done += 1;
            }
            if (done >= 3) {
                obj->unk566 = 1;
                obj->unk567 = 1;
                obj->state = 5;
            }
            break;
        }

        case 5: {
            u8 flag = 0;
            if (board_current_player_is_cpu()) {
                if (++obj->timer >= 0xF0) {
                    obj->timer = 0;
                    flag = 1;
                }
            } else if ((pad & 0x2000) || pad_api.unk14(0)) {
                flag = 1;
            }
            if (flag == 1) {
                obj->unk565 = 0;
                obj->state = 6;
            }
            break;
        }

        case 6:
            if (D_0893C00C.unk4C(&obj->unk568, 9, 0)) {
                obj->unk564 = 0;
                if (board_get_card_record(obj->unk2)->unk2 == 0) {
                    card_use_begin(board_scene_state.unk12C, board_scene_state.unk46, obj->unk2);
                    obj->state = 9;
                } else {
                    obj->state = 7;
                }
            }
            break;

        case 7:
            obj->state = 10;
            if (board_get_card_record(obj->unk2)->unk3 >= 3) {
                SubObj *p = board_get_turn_info();
                u8 id = items_get_or_default(&board_player_table, p->unk2)->unk9;
                if (board_reaction_try_begin(id, 0x1E, board_current_player_is_cpu())) {
                    obj->state = 8;
                }
            }
            break;

        case 8:
            if (board_dialogue_tick()) {
                board_dialogue_teardown();
                obj->state = 10;
            }
            break;

        case 9:
            if (card_use_tick(board_scene_state.unk12C) == 1) {
                obj->state = 10;
            }
            break;

        default: {
            u8 ret;
            board_info_panel_set_visible(board_scene_state.unk7C, 1);
            ret = obj->unk2;
            card_draw_begin(obj, 0);
            return ret;
        }
    }

    return 0xFF;
}
