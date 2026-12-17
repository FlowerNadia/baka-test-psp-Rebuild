typedef struct {
    u8 pad[6];
    s16 alpha;
} Obj6;

extern s32 (*D_0893C00C[])(s16 *, s16, s16);

s32 board_info_panel_step_alpha_by(Obj6 *a, u8 b, s32 c) {
    s16 *p = &a->alpha;
    if (b) {
        return D_0893C00C[18](p, c, 255);
    }
    return D_0893C00C[19](p, c, 0);
}
