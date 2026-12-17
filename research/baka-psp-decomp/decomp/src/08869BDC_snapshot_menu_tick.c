typedef struct {
    u32 pad0[3];
    u32 (*f0C)(s32);
    u32 (*f10)(s32);
    u32 (*f14)(s32);
} InputVtbl;

typedef struct {
    u32 pad0[0x12];
    s32 (*f48)(void *, s32, s32);
    s32 (*f4C)(void *, s32, s32);
} FadeVtbl;

typedef struct {
    u8 state;
    u8 active;
    u8 cursor;
    u8 unk3;
    u8 unk4[4];
    u8 unk8[4];
    u8 padC[2];
    u8 unkE[2];
    u8 unk10;
    u8 pad11[3];
    u16 unk14;
    u8 unk16[0xE];
    s32 unk24;
} StateStruct;

typedef struct {
    u8 pad0[0x104];
    u8 unk104;
} StructAD782C;

extern InputVtbl pad_api;
extern FadeVtbl D_0893C00C;
extern s32 snapshot_last_indices;
extern StateStruct snapshot_menu_state;
extern StructAD782C text_capture_state;

extern u8 snapshot_validate_slot(s32, u8);
extern void text_preview_refresh_pair(void);
extern void snapshot_cycle_slot(u8, s32);
extern void sound_play_rotating_effect(s32);
extern s32 snapshot_store_slot(s32, u8, u8);
extern s32 sprite_dialog_poll(void);
extern void snapshot_menu_init(s32, s32, s32);
extern s32 snapshot_stage_load(u8, u8);
extern s32 snapshot_load_delay_tick(void);
extern s32 audio_transition_both_to_sentinel(s32);

s32 snapshot_menu_tick(void) {
    u32 trg = pad_api.f10(0);
    u32 rep = pad_api.f0C(0);
    u32 hold = pad_api.f14(0);
    s32 i;

    switch (snapshot_menu_state.state) {
    case 0:
        for (i = 0; i < 3; i++) {
            snapshot_menu_state.unk4[i] = snapshot_validate_slot(0, (u8)i);
            snapshot_menu_state.unk8[i] = snapshot_validate_slot(1, (u8)i);
        }
        text_preview_refresh_pair();
        snapshot_menu_state.state = 1;
        snapshot_menu_state.active = 1;
        break;

    case 1:
        if (D_0893C00C.f48(&snapshot_menu_state.unk16, 0x20, 0xFF) != 0) {
            snapshot_menu_state.state = (snapshot_menu_state.unk10 == 0) ? 2 : 6;
        }
        break;

    case 2:
        if (hold & 0x80) {
            if (rep & 0x80) {
                snapshot_cycle_slot(snapshot_menu_state.cursor, (snapshot_menu_state.cursor == 1) ? 1 : -1);
                sound_play_rotating_effect(2);
            }
        } else if (hold & 0x20) {
            if (rep & 0x20) {
                snapshot_cycle_slot(snapshot_menu_state.cursor, (snapshot_menu_state.cursor == 1) ? -1 : 1);
                sound_play_rotating_effect(2);
            }
        } else if (rep & 0x50) {
            snapshot_menu_state.cursor ^= 1;
            sound_play_rotating_effect(2);
        } else if (trg & 0x2000) {
            if (snapshot_menu_state.cursor != 0) {
                sound_play_rotating_effect(3);
            } else {
                if (snapshot_store_slot(0, snapshot_menu_state.unkE[0], text_capture_state.unk104) != 0) {
                    snapshot_last_indices = snapshot_menu_state.unkE[0];
                    snapshot_menu_state.state = 3;
                    snapshot_menu_state.cursor = 0;
                    snapshot_menu_state.unk14 = 1;
                }
            }
        } else if (trg & 0x4000) {
            sound_play_rotating_effect(1);
            snapshot_menu_state.state = 4;
            snapshot_menu_state.unk14 = 3;
        }
        break;

    case 3:
        if (sprite_dialog_poll() != 0) {
            snapshot_menu_state.state = 4;
            snapshot_menu_state.unk3 = 0;
        }
        break;

    case 4:
        if (D_0893C00C.f4C(&snapshot_menu_state.unk16, 0x20, 0) != 0) {
            snapshot_menu_state.state = 5;
        }
        break;

    case 5:
        snapshot_menu_init(snapshot_menu_state.unk24, 1, 0);
        return (snapshot_menu_state.unk14 == 3) ? 3 : 1;

    case 6:
        if (hold & 0x80) {
            if (rep & 0x80) {
                snapshot_cycle_slot(snapshot_menu_state.cursor, (snapshot_menu_state.cursor == 1) ? 1 : -1);
                sound_play_rotating_effect(2);
            }
        } else if (hold & 0x20) {
            if (rep & 0x20) {
                snapshot_cycle_slot(snapshot_menu_state.cursor, (snapshot_menu_state.cursor == 1) ? -1 : 1);
                sound_play_rotating_effect(2);
            }
        } else if (rep & 0x50) {
            snapshot_menu_state.cursor ^= 1;
            sound_play_rotating_effect(2);
        } else if (trg & 0x2000) {
            if (snapshot_stage_load(snapshot_menu_state.cursor, snapshot_menu_state.unkE[snapshot_menu_state.cursor]) != 0) {
                snapshot_menu_state.state = 7;
                snapshot_menu_state.unk14 = 2;
            } else {
                sound_play_rotating_effect(3);
            }
        } else if (trg & 0x4000) {
            sound_play_rotating_effect(1);
            snapshot_menu_state.state = 4;
            snapshot_menu_state.unk14 = 3;
        }
        break;

    case 7:
        if (snapshot_load_delay_tick() != 0) {
            snapshot_menu_state.state = 9;
        }
        break;

    case 8:
        snapshot_menu_state.state = 6;
        break;

    case 9:
        if (audio_transition_both_to_sentinel(1) != 0) {
            snapshot_menu_state.state = 10;
        }
        break;

    case 10:
        snapshot_menu_state.state = 11;
        snapshot_menu_state.active = 0;
        break;

    case 11:
        snapshot_menu_init(snapshot_menu_state.unk24, 1, 0);
        return 2;

    default:
        snapshot_menu_init(snapshot_menu_state.unk24, 1, 0);
        return 3;
    }

    return 0;
}
