typedef struct {
    union {
        u32 uv;
        struct {
            u16 u, v;
        } s;
    } t;
    s32 color;
    s16 x, y;
    s32 unk;
} Draw;

typedef struct {
    u16 a, b, w, h;
} Tex;

typedef struct {
    u8 pad[12];
    u8 data[36];
} Res48;

typedef struct {
    u8 pad0;
    u8 count;
    u8 pad1[2];
    s16 off_x;
    u8 pad2[22];
} Entry28;

typedef struct {
    u8 pad0[0x2FC];
    Entry28 entries[54];
    u8 pad1[0xC58 - 0x2FC - 54 * 28];
    s16 x, y;
} Config;

typedef struct {
    s32 value;
} Color;

static inline Color make_color(s32 c) {
    Color r;
    r.value = c;
    return r;
}

extern Config dialogue_script_state;
extern Res48 dialogue_texture_slots[10];
extern Draw dialogue_tile_draw_params[7];
extern Tex dialogue_tile_sizes[7];

extern void texture_bind_with_offsets(void *, s32, s32);
extern void draw_textured_tile(void *, void *, s32, s32);

void dialogue_draw_label(u8 a, s32 color, s16 dx, u16 unused) {
    s32 i;
    if (dialogue_script_state.entries[a].count) {
        dialogue_tile_draw_params[2].color = make_color(color).value;
        dialogue_tile_draw_params[2].x = dialogue_script_state.x + dialogue_script_state.entries[a].off_x + dx + 69;
        dialogue_tile_draw_params[2].y = dialogue_script_state.y + 171;
        texture_bind_with_offsets(dialogue_texture_slots[a].data, 1, 1);
        dialogue_tile_draw_params[2].t.uv = 0x480000;
        for (i = 0; i < dialogue_script_state.entries[a].count; i++) {
            draw_textured_tile(&dialogue_tile_draw_params[2], &dialogue_tile_sizes[2], 0, 0);
            dialogue_tile_draw_params[2].x += 16;
            dialogue_tile_draw_params[2].t.s.u += 18;
        }
    }
}
