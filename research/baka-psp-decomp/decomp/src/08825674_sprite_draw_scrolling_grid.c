extern s32 sprite_draw_id_at(u16, s16, s16, s32, s32);

void sprite_draw_scrolling_grid(u16 id, u32 *phase, u16 step, s32 arg) {
    u16 y, x;
    u16 nx, ny;
    s32 i, j;
    s32 neg;
    if (++*phase >= step) {
        *phase = 0;
    }
    nx = 640 / (s32)step + 1;
    ny = 448 / (s32)step + 1;
    y = -*phase;
    for (j = 0; j < ny; j++) {
        neg = -(s32)step;
        x = neg + *phase;
        for (i = 0; i < nx; i++) {
            sprite_draw_id_at(id, (s16)x, (s16)y, 65535, arg);
            x += step;
        }
        y += step;
    }
}
