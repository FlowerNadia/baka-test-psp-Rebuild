typedef struct {
    u8 p[0x10];
    s16 timer;
    u8 enabled;
    u8 pad;
    s16 offsets[6];
    u8 q[32];
} UI;

extern UI board_intro_state;

typedef struct {
    u8 p[0x4A0];
    u8 *resource;
} Resources;

extern Resources sprite_resource_table;

typedef struct {
    u8 p[12];
    f32 (*angle)(u8);
} API;

extern API D_0893C00C;

extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void board_intro_draw_rotating_banner(s32, s32, s16, f32);
extern void sprite_draw_tile_at(s32, u32, s16, s32, s32, s32);

static inline u32 pack(u32 w) {
    union {
        u32 word;
        s16 xy[2];
    } v;
    v.word = w;
    return v.word;
}

void board_intro_draw_split_banner(void) {
    s16 old = 0, v = 0;
    if (board_intro_state.enabled) {
        if (board_intro_state.timer < 64) {
            f32 a;
            sprite_set_active_resource(74);
            texture_bind_with_offsets(sprite_resource_table.resource + 12, 1, 1);
            a = D_0893C00C.angle(board_intro_state.timer);
            a *= 6.2831855f;
            board_intro_draw_rotating_banner(244, 136, (s16)(board_intro_state.timer * 255 / 64), a);
        } else {
            s32 i;
            sprite_set_active_resource(74);
            texture_bind_with_offsets(sprite_resource_table.resource + 12, 1, 1);
            for (i = 0; i < 6; i++) {
                u32 uv = pack(0x015A0000 + i * 58);
                old = board_intro_state.offsets[i];
                v = -old;
                if (i % 2 == 0) {
                    v = old;
                }
                sprite_draw_tile_at(329, uv, (s16)(i * 46 + v + 104), 108, 0xFFFF, -1);
            }
        }
    }
}