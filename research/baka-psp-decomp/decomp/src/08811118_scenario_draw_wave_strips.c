typedef struct {
    u32 uv;
    u32 color;
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vertex;

typedef struct {
    u8 pad0[0x1B1];
    u8 mode;
    s16 timer;
    s16 phase;
} State_08AEDEB0;

extern Vertex D_08957D80[4];
extern State_08AEDEB0 dialogue_script_state;
extern f32 D_08AEEBE8[256];

extern void render_set_vertex_depth(s32);
extern void render_draw_2d_triangle_strip(void *, s32);

void scenario_draw_wave_strips(u8 arg0, u32 arg1, s16 arg2, s16 arg3) {
    u32 amp;
    u16 width;
    s16 phase;
    s16 y;
    s32 v_y;
    s32 i;

    if (arg0 != 1) {
        return;
    }

    switch (dialogue_script_state.mode) {
        case 0:
            if (dialogue_script_state.timer <= 128) {
                amp = (u32)(dialogue_script_state.timer * 16) >> 7;
                break;
            } else {
                u32 t = dialogue_script_state.timer - 128;
                amp = 16 - ((t * 14) >> 6);
                break;
            }
        case 1:
            if (dialogue_script_state.timer <= 128) {
                amp = (u32)(dialogue_script_state.timer * 18) >> 7;
                break;
            } else {
                u32 t = dialogue_script_state.timer - 128;
                amp = 18 - ((t * 16) >> 6);
                break;
            }
        case 2:
            amp = (u32)(dialogue_script_state.timer * 2) >> 6;
            break;
        default:
            return;
    }

    phase = dialogue_script_state.phase;
    phase *= 4;
    width = (amp << 1) + 480;
    v_y = arg3;
    y = arg3;
    render_set_vertex_depth(2);

    for (i = 0; i < 4; i++) {
        D_08957D80[i].color = arg1;
    }

    for (i = 0; i < 136; i++) {
        s16 x = (s16)((f32)amp * D_08AEEBE8[(y + phase) & 0xFF]);
        s32 v = v_y;
        u32 uv;
        x += arg2;
        x -= amp;

        if (v < 0) {
            v = 0;
        } else if (v > 270) {
            v = 270;
        }

        uv = v << 16;
        D_08957D80[0].uv = uv;
        D_08957D80[1].uv = uv + 0x20000;
        D_08957D80[2].uv = uv + 480;
        D_08957D80[3].uv = D_08957D80[2].uv + 0x20000;

        D_08957D80[0].x = D_08957D80[1].x = x;
        D_08957D80[0].y = D_08957D80[2].y = y;
        D_08957D80[2].x = D_08957D80[3].x = x + width;
        D_08957D80[1].y = D_08957D80[3].y = y + 2;

        render_draw_2d_triangle_strip(D_08957D80, 4);
        y += 2;
        v_y += 2;
    }
}
