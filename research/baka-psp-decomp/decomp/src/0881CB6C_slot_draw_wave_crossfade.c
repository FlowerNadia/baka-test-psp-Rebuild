typedef struct {
    u8 p[9];
    u8 mode;
    u8 p2[2];
    u16 a, b;
    u8 p3[8];
    u32 alpha;
    u8 p4[22];
    u16 flag;
    s32 handle;
    u8 pad[72];
} State;

extern State D_0896AC30[];
extern s32 libc_abs_s32(s32);
extern void scenario_advance_wave_phase(void);
extern void slot_draw_wave_layer(s32, u8, u32, s16, s16);

void slot_draw_wave_crossfade(u8 id, s16 x, s16 y) {
    State *p = &D_0896AC30[id];
    u8 mode = p->mode, other = mode ^ 1;
    s32 r = libc_abs_s32(p->handle);
    u32 alpha;

    if (p->alpha != 255) {
        alpha = p->alpha;
    } else {
        alpha = (u32)(r * 255) >> 8;
    }

    scenario_advance_wave_phase();
    p->flag = 1;
    if (p->b != 65535 && p->a != 65535) {
        if (r == 256) {
            if (p->a != 65535) {
                slot_draw_wave_layer(id, mode, p->alpha, x, y);
            }
        } else if (p->handle >= 0) {
            slot_draw_wave_layer(id, mode, p->alpha, x, y);
        } else {
            slot_draw_wave_layer(id, other, p->alpha, x, y);
            slot_draw_wave_layer(id, mode, alpha, x, y);
        }
    }
}
