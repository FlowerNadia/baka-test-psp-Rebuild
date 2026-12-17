extern void slot_action_build_quad(s32, s32, s16, s16, u32);
extern void draw_textured_tile(void *, void *, s32, s32);
extern s16 D_08935518[][4];
extern u8 D_08958820[], D_08935508[], D_FFFFFF;

void slot_action_draw_8_fading_pair(void *a, u8 *b, s16 x, s16 y, u32 color) {
    u32 alpha;
    u8 index = b[2];
    u32 c;
    s16 *p;
    if (index < 9) {
        if (index >= 6) {
            alpha = (u16)(((color & 0xff000000) >> 24) * (9 - index) / 3U);
            if ((s32)alpha >= 256)
                alpha = 255;
        } else {
            alpha = (color & 0xff000000) >> 24;
        }
        c = (alpha << 24) | (color & (u32)&D_FFFFFF);
        p = D_08935518[index];
        slot_action_build_quad(8, 0, x + p[0], y + p[1], c);
        draw_textured_tile(D_08958820, D_08935508, 0, 0);
        p = D_08935518[b[2]];
        slot_action_build_quad(8, 1, x + p[2] + *(u16 *)((u8 *)a + 8), y + p[3], c);
        draw_textured_tile(D_08958820 + 64, D_08935508 + 8, 0, 0);
    }
}
