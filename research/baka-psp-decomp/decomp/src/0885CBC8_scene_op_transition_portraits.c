extern s32 slot_prepare_image(s32, u16);
extern s32 slot_show_image_step(s32, u16, s32);
extern void texture_upload_region(void *, void *);
extern void choice_anim_set_amplitude(s32);
extern void choice_items_init_wave(void *, s32, s32, s32, s32);
extern s32 wave_items_step(void *, s32);
extern void memset(void *, s32, u32);

typedef struct {
    u8 pad0[6];
    u8 unk6;
    u8 state;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 flags;
    u8 padD[2];
    u8 unkF;
    u8 pad10[4];
    s16 a14;
    s16 a16;
    u8 pad18[4];
    s16 a1c;
    s16 a1e;
    u8 pad20[2];
    u8 unk22;
    u8 pad23[3];
    u8 f26;
    u8 f27;
    u8 pad28[4];
    u8 r2c[12];
    u8 r38[12];
    u16 *pc;
} Obj5CBC8;

extern Obj5CBC8 board_reaction_state;
extern u8 *asset_shared_scratch;
extern struct {
    u8 pad[0x3F0];
    void *a;
    u8 gap[12];
    void *b;
} sprite_resource_table;
extern struct {
    u8 pad[0x48];
    s32 (*fn48)(s16 *, s32, s32);
    s32 (*fn4C)(s16 *, s32, s32);
} D_0893C00C;

static inline void play(void *p, u8 mode) {
    choice_anim_set_amplitude(296);
    choice_items_init_wave(p, 1, 0, mode, 0);
}

static inline u8 ready(void *p, s32 active) {
    u8 r = 1;
    if (active) {
        r = wave_items_step(p, 0) != 0;
    }
    return r;
}

static inline u8 step_down(s16 *p) {
    return D_0893C00C.fn4C(p, 0x20, 0) != 0;
}

static inline u8 step_up(s16 *p) {
    return D_0893C00C.fn48(p, 0x20, 0xFF) != 0;
}

static inline u8 is_none(s32 v) {
    return v == 0xFFFF;
}

static inline void set_flag(u8 bit, u8 clear) {
    if (clear) {
        board_reaction_state.flags &= ~bit;
    } else {
        board_reaction_state.flags |= bit;
    }
}

static inline u8 fade_out_all(void) {
    u8 n = 0;
    choice_anim_set_amplitude(296);
    n += ready(board_reaction_state.r2c, board_reaction_state.f26);
    n += ready(board_reaction_state.r38, board_reaction_state.f27);
    n += (board_reaction_state.flags & 1) ? 1 : step_down(&board_reaction_state.a1c);
    n += (board_reaction_state.flags & 2) ? 1 : step_down(&board_reaction_state.a1e);
    n += (board_reaction_state.flags & 1) ? 1 : step_down(&board_reaction_state.a14);
    n += (board_reaction_state.flags & 2) ? 1 : step_down(&board_reaction_state.a16);
    return n >= 6;
}

static inline u8 fade_in_all(void) {
    u8 n = 0;
    n += (board_reaction_state.flags & 1) ? step_up(&board_reaction_state.a1c) : 1;
    n += (board_reaction_state.flags & 2) ? step_up(&board_reaction_state.a1e) : 1;
    return n >= 2;
}

void scene_op_transition_portraits(void) {
    u8 cnt = 0;

    if (board_reaction_state.state == 0) {
        switch (*board_reaction_state.pc) {
            case 0xFF09:
                board_reaction_state.unkB = 2;
                board_reaction_state.unk22 = 1;
                set_flag(2, is_none(board_reaction_state.pc[1]));
                set_flag(1, is_none(board_reaction_state.pc[2]));
                board_reaction_state.unkA = 2;
                board_reaction_state.unk8 = board_reaction_state.unkF;
                board_reaction_state.unk9 = board_reaction_state.unkF;
                if ((board_reaction_state.flags & 1) && (board_reaction_state.f26 != 1)) {
                    board_reaction_state.f26 = 1;
                    play(board_reaction_state.r2c, 0);
                }
                if ((board_reaction_state.flags & 2) && (board_reaction_state.f27 != 1)) {
                    board_reaction_state.f27 = 1;
                    play(board_reaction_state.r38, 0);
                }
                break;
            case 0xFF0B:
                board_reaction_state.unkB = 1;
                board_reaction_state.unk6 = 1;
                board_reaction_state.unk22 = 1;
                set_flag(1, is_none(board_reaction_state.pc[1]));
                board_reaction_state.unkA = 0;
                board_reaction_state.unk8 = board_reaction_state.unkF;
                if ((board_reaction_state.flags & 1) && (board_reaction_state.f26 != 1)) {
                    board_reaction_state.f26 = 1;
                    play(board_reaction_state.r2c, 0);
                }
                break;
            case 0xFF0A:
                board_reaction_state.unkB = 1;
                board_reaction_state.unk6 = 2;
                board_reaction_state.unk22 = 2;
                set_flag(2, is_none(board_reaction_state.pc[1]));
                board_reaction_state.unkA = 1;
                board_reaction_state.unk9 = board_reaction_state.unkF;
                if ((board_reaction_state.flags & 2) && (board_reaction_state.f27 != 1)) {
                    board_reaction_state.f27 = 1;
                    play(board_reaction_state.r38, 0);
                }
                break;
        }
        board_reaction_state.state = 1;
    } else if (board_reaction_state.state == 1) {
        if (fade_out_all()) {
            if (board_reaction_state.a14 == 0) {
                memset(asset_shared_scratch, 0, 0x2000);
                texture_upload_region(sprite_resource_table.a, asset_shared_scratch);
            }
            if (board_reaction_state.a16 == 0) {
                memset(asset_shared_scratch + 0x2000, 0, 0x2000);
                texture_upload_region(sprite_resource_table.b, asset_shared_scratch + 0x2000);
            }
            board_reaction_state.state = 2;
        }
    } else if (board_reaction_state.state == 2) {
        switch (board_reaction_state.unkA) {
            case 2:
                if (slot_prepare_image(5, board_reaction_state.pc[1])) {
                    cnt++;
                    if (slot_prepare_image(0, board_reaction_state.pc[2])) {
                        cnt++;
                    }
                }
                break;
            case 0:
                if (slot_prepare_image(0, board_reaction_state.pc[1])) {
                    cnt++;
                }
                break;
            case 1:
                if (slot_prepare_image(5, board_reaction_state.pc[1])) {
                    cnt++;
                }
                break;
        }
        if (cnt >= board_reaction_state.unkB) {
            board_reaction_state.state = 3;
        }
    } else if (board_reaction_state.state == 3) {
        switch (board_reaction_state.unkA) {
            case 2:
                if (slot_show_image_step(5, board_reaction_state.pc[1], 0x20)) {
                    cnt++;
                }
                if (slot_show_image_step(0, board_reaction_state.pc[2], 0x20)) {
                    cnt++;
                }
                break;
            case 0:
                if (slot_show_image_step(0, board_reaction_state.pc[1], 0x20)) {
                    cnt++;
                }
                break;
            case 1:
                if (slot_show_image_step(5, board_reaction_state.pc[1], 0x20)) {
                    cnt++;
                }
                break;
        }
        if (cnt >= board_reaction_state.unkB) {
            board_reaction_state.state = 4;
        }
    } else if (board_reaction_state.state == 4) {
        if (fade_in_all()) {
            board_reaction_state.pc += board_reaction_state.unkB + 1;
            board_reaction_state.state = 0;
        }
    }
}
