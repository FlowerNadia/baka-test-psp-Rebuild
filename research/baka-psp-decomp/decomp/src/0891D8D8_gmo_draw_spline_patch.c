extern u32 gmo_command_cursor[];
extern void gmo_emit_spline_commands(void *, u32, s32, s32, u32, u32, void *, void *);

typedef struct {
    u32 a, flags;
    s32 x, y;
    u16 index;
} DrawInfo;

void gmo_draw_spline_patch(u32 *a, DrawInfo *b) {
    u32 f = b->flags;
    void *t = &b->index;
    s32 bx = b->x;
    u32 w = *a;
    void *v = a + 4;
    s32 by = b->y;
    u32 x = __builtin_allegrex_ext(f, 12, 2);
    u32 y = __builtin_allegrex_ext(f, 14, 2);

    if (f & 0x100) {
        s32 stride = (s32)w >> 24;
        s32 n = __builtin_allegrex_ext(w, 18, 3);
        w = __builtin_allegrex_ins(w, 0, 12, 1);
        t = 0;
        stride += n * stride;
        v = (u8 *)v + stride * b->index;
    }
    {
        u32 *base = gmo_command_cursor - 2;
        if (base[3] < base[2] + 0x24) {
            base[3] = 0;
        } else {
            w = __builtin_allegrex_ins(w, 0, 24, 8);
            gmo_emit_spline_commands(gmo_command_cursor, w, bx, by, x, y, t, v);
        }
    }
}
