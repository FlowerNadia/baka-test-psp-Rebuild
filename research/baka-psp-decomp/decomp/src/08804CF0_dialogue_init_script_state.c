typedef struct {s32 unk0,unk4,unk8,unkC;} Header;
typedef struct {
u8 * unk0;
void * unk4;
u16 unk8;
u8 unkA;
u8 unkB;
u8 unkC;
u8 unkD;
u8 unkE;
u8 unkF;
s8 unk10;
u8 unk11;
u8 unk12;
u8 unk13;
u8 unk14;
u8 pad15[3];
u16 unk18;
u8 pad1a[3];
u8 unk1D;
u8 pad1e[46];
u16 unk4C;
u16 unk4E;
u8 pad50[308];
u16 unk184;
u8 unk186;
u8 pad187[25];
u8 unk1A0;
u8 pad1a1[125];
u8 unk21E;
u8 pad21f[1];
u8 unk220;
u8 unk221;
u8 unk222;
u8 pad223[141];
u16 unk2B0;
u16 unk2B2;
u8 pad2b4[96];
u8 unk314;
u8 pad315[27];
u8 unk330;
u8 pad331[367];
u16 unk4A0;
u8 unk4A2;
u8 unk4A3;
u8 pad4a4[1176];
s32 unk93C;
s32 unk940;
s32 unk944;
s32 unk948;
s32 * unk94C;
void * unk950;
u8 pad954[772];
u16 unkC58;
u16 unkC5A;
u8 padc5c[4];
u8 unkC60;
u8 unkC61;
u8 padc62[4];
u8 unkC66;
u8 unkC67;
u8 padc68[3];
u8 unkC6B;
s32 unkC6C;
s32 unkC70;
u8 unkC74;
u8 unkC75;
u16 unkC76;
u16 unkC78;
u8 unkC7A;
u8 unkC7B;
u8 padc7c[4];
s32 unkC80;
u8 padc84[4];
Header * unkC88;
u8 * unkC8C;
u8 padc90[8];
s32 unkC98;
} T_D_08AEDEB0;
extern T_D_08AEDEB0 dialogue_script_state;
typedef struct {
s32 unk0;
s32 unk4;
u8 pad8[84];
u16 unk5C;
u8 pad5e[78];
u16 unkAC;
u8 unkAE;
u8 unkAF;
u8 padb0[4];
s32 unkB4;
u8 padb8[8];
u8 unkC0;
u8 unkC1;
u8 padc2[62];
s32 unk100;
} T_D_08AED0B0;
extern T_D_08AED0B0 scenario_session;
typedef struct {
u8 pad0[8];
u8 unk8;
} T_D_08AEEB78;
extern T_D_08AEEB78 game_runtime_flags;
/* m2c draft; not matched. */
void dialogue_init_noop();                                  /* extern */
void *script_get_text_ptr(s32);                           /* extern */
void dialogue_clear_window_text(u8);                                /* extern */
void dialogue_restore_slot_kinds(s32, u8);                           /* extern */
void dialogue_restore_history_buffers();                                  /* extern */
void screen_effect_clear();                                  /* extern */
void screen_effect_init_noop();                                  /* extern */
void dialogue_fade_reset();                                  /* extern */
void dialogue_tint_reset();                                  /* extern */
void init_grid_mesh();                                  /* extern */
void dialogue_flush_page(s32, s32, s32);                         /* extern */
void dialogue_init_labels();                                  /* extern */
void dialogue_clear_label(s32);                                 /* extern */
void dialogue_reset_sliding_label(s32);                                 /* extern */
void msg_clear_sliding_caption();                                  /* extern */
void dialogue_reset_boxed_label(s32);                                 /* extern */
void msg_clear_center_caption();                                  /* extern */
void choice_flush_texture();                                  /* extern */
void choice_clear_texture();                                  /* extern */
void dialogue_init_tile_advances();                                  /* extern */
void dialogue_slots_init();                                  /* extern */
void choice_reset_rows(s32);                                 /* extern */
void particles_start_preset(s32, s32, s32, s32);                        /* extern */
void backlog_reset();                                  /* extern */
void dialogue_init_audio_state();                                  /* extern */
void script_image_reset();                                  /* extern */
void script_image2_reset();                                  /* extern */
void msg_restore_auto_mode();                                  /* extern */
s8 event_hook_query(s32, s32);                           /* extern */
void scenario_clamp_stats();                                  /* extern */
void text_capture_reset(u8);                                /* extern */
void text_configure_grid(s32, s32, s32, s32, s32, s32);                  /* extern */
void libc_copy_bytes(void *, void *, s32);                 /* extern */
void memset(void *, s32, s32);                      /* extern */

s32 dialogue_init_script_state(s32 arg0) {
    u8 sp0[1];
    u16 invalid;
    s32 temp_6,tempC,temp4;
    s32 var_18;
    void *temp_19;

    dialogue_script_state.unk0 = dialogue_script_state.unkC8C;
    dialogue_script_state.unk4 = (void *) (dialogue_script_state.unkC8C + *(s32 *)dialogue_script_state.unkC8C);
    dialogue_script_state.unk8 = 0;
    dialogue_script_state.unkA = 0;
    dialogue_script_state.unkB = 3U;
    dialogue_script_state.unkC = 0;
    dialogue_script_state.unkD = 0;
    dialogue_script_state.unkE = 0;
    dialogue_script_state.unkF = 0;
    dialogue_script_state.unk10 = -1;
    dialogue_script_state.unk11 = 0;
    dialogue_script_state.unk12 = 0;
    dialogue_script_state.unk13 = 1;
    dialogue_script_state.unk14 = 0;
    dialogue_script_state.unk18 = 0;
    dialogue_script_state.unk1D = 0;
    dialogue_script_state.unk4C = 0;
    dialogue_script_state.unk4E = 0;
    dialogue_script_state.unkC58 = 0;
    dialogue_script_state.unkC5A = 0;
    dialogue_script_state.unk220 = 0U;
    dialogue_script_state.unk222 = 0;
    arg0 = (u8)arg0;
    dialogue_script_state.unk2B2 = 0;
    invalid=0xffff;
    temp_19 = (u8 *)&dialogue_script_state + 0x49C;
    if (arg0 != 0) {
        dialogue_script_state.unk221 = 1;
        dialogue_script_state.unkC7A = 1;
        dialogue_script_state.unk2B0 = 0;
    }
    sp0[0] = arg0;
    dialogue_script_state.unk314 = 0xFF;
    dialogue_script_state.unk330 = 0xFF;
    dialogue_script_state.unk21E = 0xFF;
    dialogue_script_state.unkC66 = 0x16;
    dialogue_script_state.unkC67 = 3;
    dialogue_script_state.unkC6C = 0;
    dialogue_script_state.unkC70 = 0;
    dialogue_script_state.unkC74 = 0;
    dialogue_script_state.unkC75 = 0;
    dialogue_script_state.unkC76 = invalid;
    dialogue_script_state.unkC80 = 0;
    dialogue_script_state.unkC78 = invalid;
    dialogue_script_state.unkC7B = 0U;
    memset((u8 *)&dialogue_script_state + 0x414, 0, 0x88);
    dialogue_init_noop();
    msg_restore_auto_mode();
    dialogue_init_labels();
    choice_reset_rows(1);
    dialogue_clear_window_text(sp0[0]);
    dialogue_fade_reset();
    dialogue_init_audio_state();
    backlog_reset();
    dialogue_tint_reset();
    screen_effect_clear();
    init_grid_mesh();
    particles_start_preset(0, 0, 0, 0);
    dialogue_slots_init();
    dialogue_init_tile_advances();
    memset(temp_19, 0, 4);
    dialogue_script_state.unk4A0 = invalid;
    dialogue_script_state.unk4A2 = 0;
    dialogue_script_state.unk4A3 = 0;
    scenario_session.unkAF = (u8) game_runtime_flags.unk8;
    text_capture_reset(game_runtime_flags.unk8);
    script_image_reset();
    script_image2_reset();
    screen_effect_init_noop();
    dialogue_clear_label(0);
    choice_clear_texture();
    dialogue_reset_sliding_label(0);
    msg_clear_sliding_caption();
    dialogue_reset_boxed_label(0);
    msg_clear_center_caption();
    dialogue_script_state.unkB = (u8) scenario_session.unkC0;
    dialogue_script_state.unk220 = (u8) scenario_session.unkC1;
    dialogue_script_state.unkC6C = (s32) scenario_session.unk100;
    dialogue_restore_slot_kinds(scenario_session.unk100, scenario_session.unkC1);
    temp_6 = dialogue_script_state.unkC88->unk8;
    dialogue_script_state.unk93C = (s32) dialogue_script_state.unkC88->unk0;
    temp4=dialogue_script_state.unkC88->unk4;
    tempC=dialogue_script_state.unkC88->unkC;
    dialogue_script_state.unk940 = temp4;
    dialogue_script_state.unk944 = temp_6;
    dialogue_script_state.unk948 = tempC;
    dialogue_script_state.unk94C = (void *) ((u8 *)dialogue_script_state.unkC88 + dialogue_script_state.unk93C);
    dialogue_script_state.unk950 = (void *) ((u8 *)dialogue_script_state.unkC88 + temp_6);
    text_configure_grid(0, 0, 0x16, 3, 0x4800, 1);
    if (scenario_session.unkB4 != 0) {
        dialogue_script_state.unk4 = script_get_text_ptr(scenario_session.unkB4 & 0xFFFF);
        *(u16 *)((u8 *)&scenario_session+0x5C)=invalid;
        scenario_session.unkB4 = 0;
        scenario_session.unk0 = 0;
        scenario_session.unk4 = 0;
        dialogue_script_state.unkC6B = 0;
        var_18 = scenario_session.unk4 & 0xFFFF;
    } else {
        if (scenario_session.unk5C != 0xFFFF) {
        dialogue_script_state.unk4 = (void *) (dialogue_script_state.unkC8C + *(dialogue_script_state.unk94C + scenario_session.unk5C));
        libc_copy_bytes((u8 *)&dialogue_script_state + 0x19C, (u8 *)&scenario_session + 0x1D0, 0x5C);
        libc_copy_bytes((u8 *)&dialogue_script_state + 0x20, (u8 *)&scenario_session + 0x504, 0x20);
        libc_copy_bytes((u8 *)&dialogue_script_state + 0x95C, (u8 *)&scenario_session + 0x22C, 0x2D8);
        dialogue_restore_history_buffers();
        dialogue_script_state.unkC6B = 1;
        libc_copy_bytes(temp_19, (u8 *)&scenario_session + 0xB8, 8);
        dialogue_script_state.unk4A2 = 0;
        dialogue_script_state.unk4A3 = 0;
        dialogue_script_state.unkC7B = (u8) dialogue_script_state.unk1A0;
        dialogue_script_state.unk184 = (u16) scenario_session.unkAC;
        dialogue_script_state.unk186 = (u8) scenario_session.unkAE;
        var_18 = scenario_session.unk4 & 0xFFFF;
        } else {

            scenario_session.unk0 = 0;
            scenario_session.unk4 = 0;
            dialogue_script_state.unkC6B = 0;
            var_18 = scenario_session.unk4 & 0xFFFF;
            goto done;
        }
    }
done:
    dialogue_script_state.unkC60 = event_hook_query(2, var_18);
    dialogue_script_state.unkC61 = 0;
    dialogue_flush_page(dialogue_script_state.unkC98, 0, 0);
    choice_flush_texture();
    scenario_clamp_stats();
    return 0;
}
