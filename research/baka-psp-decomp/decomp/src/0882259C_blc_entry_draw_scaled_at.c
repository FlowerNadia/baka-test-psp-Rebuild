typedef struct {
    u16 x, y, sx, sy;
    s32 pad, e;
    s16 b, c, d;
} Params;

extern Params D_08958B08;
extern s32 blc_entry_busy(u16);
extern void blc_entry_bind_texture(u16);
extern void draw_textured_tile(void *, void *, u8, u8);

static inline void draw_helper(u8 f, u8 g) {
    draw_textured_tile((u8 *)&D_08958B08 + 8, &D_08958B08, f, g);
}

void blc_entry_draw_scaled_at(u16 a, s16 b, s16 c, s32 d, s32 e, u8 f, u8 g, f32 scale) {
    if (!blc_entry_busy(a)) {
        s32 v;
        blc_entry_bind_texture(a);
        v = (s32)(scale * 128.0f);
        D_08958B08.sx = v;
        D_08958B08.sy = v;
        D_08958B08.b = b;
        D_08958B08.c = c;
        D_08958B08.d = d;
        D_08958B08.e = e;
        draw_helper(f, g);
        D_08958B08.sx = 128;
        D_08958B08.sy = 128;
    }
}
