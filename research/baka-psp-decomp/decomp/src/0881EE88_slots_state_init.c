typedef struct {
    u8 *ptr0;
    u8 *ptr1;
    u8 pad08[0x24];
    s16 unk2C;
    u8 pad2E[0x1B];
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 pad4C[0x34];
} Sub80;

typedef struct {
    Sub80 rec[7];
    u8 pad380[0x13];
    u8 unk393;
    u8 unk394;
    s8 unk395;
    u8 pad396[2];
    u8 unk398;
    u8 unk399;
    u8 pad39A[0x16];
    u8 unk3B0;
    u8 unk3B1;
    u8 unk3B2;
    u8 unk3B3;
    u8 pad3B4[5];
    u8 unk3B9;
    u8 pad3BA[0x16];
} StructAC30;

typedef struct {
    u8 *ptr;
    u8 pad04[0x10];
    s32 unk14;
    u8 pad18[0xC];
} Sub24;

typedef struct {
    Sub24 sub[2];
} Struct58030;

typedef struct {
    u8 pad00[0xFC];
    u8 unkFC;
} StructAED0B0;

extern StructAC30 D_0896AC30;
extern Struct58030 D_08958030[7];
extern u16 D_089314AC[7][2];
extern StructAED0B0 scenario_session;

extern void memset(void *, s32, s32);
extern void slot_groups_init(u8 *);
extern void slots_reset_bank_alpha_and_kind(void);
extern void slot_anim_reset_all(void);
extern void slot_try_change_anim_mode(u8, u8);
extern void slot_record_init(u8);
extern s32 texture_vram_address(s32);
extern void slot_set_action(u8, u8);
extern void unused_noop_n(void);
extern void slots_set_text_speech_flag(u8);

void slots_state_init(u8 arg0, u8 arg1, u8 *arg2, u8 arg3) {
    s32 i;

    scenario_session.unkFC = 0;
    memset(&D_0896AC30, 0, sizeof(D_0896AC30));
    D_0896AC30.unk395 = -2;
    D_0896AC30.unk394 = 0;
    slot_groups_init(arg2);
    slots_reset_bank_alpha_and_kind();
    D_0896AC30.unk398 = arg0 >> 4;
    D_0896AC30.unk399 = arg0 & 0xF;
    D_0896AC30.unk393 = 0xFF;
    D_0896AC30.unk3B9 = 0xFF;
    D_0896AC30.unk3B0 = arg1;
    D_0896AC30.unk3B1 = arg3;
    D_0896AC30.unk3B2 = 0;
    D_0896AC30.unk3B3 = 0;
    slot_anim_reset_all();
    if (arg1 == 1) {
        slot_try_change_anim_mode(0, 1);
        slot_try_change_anim_mode(2, 1);
        slot_try_change_anim_mode(3, 1);
        slot_try_change_anim_mode(4, 1);
        slot_try_change_anim_mode(5, 1);
        slot_try_change_anim_mode(6, 1);
    }
    for (i = 0; i < 7; i++) {
        slot_record_init(i);
    }

    D_0896AC30.rec[0].unk2C = 0x54;
    D_0896AC30.rec[0].unk49 = 2;
    D_0896AC30.rec[0].unk4A = 8;
    D_0896AC30.rec[0].unk4B = 0x20;

    D_0896AC30.rec[1].unk2C = 0;
    D_0896AC30.rec[1].unk49 = 0;
    D_0896AC30.rec[1].unk4A = 1;
    D_0896AC30.rec[1].unk4B = 1;

    D_0896AC30.rec[2].unk2C = 0x54;
    D_0896AC30.rec[2].unk49 = 2;
    D_0896AC30.rec[2].unk4A = 0x10;
    D_0896AC30.rec[2].unk4B = 0x20;

    for (i = 3; i < 7; i++) {
        D_0896AC30.rec[i].unk2C = 0x54;
        D_0896AC30.rec[i].unk49 = 2;
        D_0896AC30.rec[i].unk4A = 0x10;
        D_0896AC30.rec[i].unk4B = 0x10;
    }

    D_0896AC30.rec[5].unk2C = 0x54;
    D_0896AC30.rec[5].unk49 = 2;
    D_0896AC30.rec[5].unk4A = 8;
    D_0896AC30.rec[5].unk4B = 0x20;

    D_0896AC30.rec[0].ptr0 = arg2 + 0xBA000;
    D_0896AC30.rec[0].ptr1 = D_0896AC30.rec[0].ptr0 + 0x20000;
    D_0896AC30.rec[1].ptr0 = D_0896AC30.rec[0].ptr1 + 0x20000;
    D_0896AC30.rec[1].ptr1 = D_0896AC30.rec[1].ptr0 + 0x22000;
    D_0896AC30.rec[2].ptr0 = D_0896AC30.rec[1].ptr1 + 0x22000;
    D_0896AC30.rec[2].ptr1 = D_0896AC30.rec[2].ptr0 + 0x40000;
    D_0896AC30.rec[3].ptr0 = D_0896AC30.rec[2].ptr1 + 0x40000;
    D_0896AC30.rec[3].ptr1 = D_0896AC30.rec[3].ptr0 + 0x20000;
    D_0896AC30.rec[4].ptr0 = D_0896AC30.rec[3].ptr1 + 0x20000;
    D_0896AC30.rec[4].ptr1 = D_0896AC30.rec[4].ptr0 + 0x20000;
    D_0896AC30.rec[6].ptr0 = D_0896AC30.rec[4].ptr1 + 0x20000;
    D_0896AC30.rec[6].ptr1 = D_0896AC30.rec[6].ptr0 + 0x20000;

    for (i = 0; i < 7; i++) {
        D_08958030[i].sub[0].ptr = D_0896AC30.rec[i].ptr0;
        D_08958030[i].sub[1].ptr = D_0896AC30.rec[i].ptr1;
        D_08958030[i].sub[0].unk14 = texture_vram_address(D_089314AC[i][0]);
        D_08958030[i].sub[1].unk14 = texture_vram_address(D_089314AC[i][1]);
        slot_set_action(i, 0xFF);
    }

    unused_noop_n();

    D_0896AC30.rec[5].ptr0 = D_0896AC30.rec[6].ptr1 + 0x20000;
    D_0896AC30.rec[5].ptr1 = D_0896AC30.rec[5].ptr0 + 0x20000;
    D_08958030[5].sub[0].ptr = D_0896AC30.rec[5].ptr0;
    D_08958030[5].sub[1].ptr = D_0896AC30.rec[5].ptr1;
    D_08958030[5].sub[0].unk14 = texture_vram_address(D_089314AC[5][0]);
    D_08958030[5].sub[1].unk14 = texture_vram_address(D_089314AC[5][1]);
    slot_set_action(5, 0xFF);
    slots_set_text_speech_flag(0);
}
