typedef struct GuState {
    u32 pad[2];
    u32 *cur;
    u8 gap[148];
    s32 width, height, enabled, x0, y0, x1, y1;
    u8 gapbc[40];
    s32 texEnable, texMode, texComp;
} GuState;

static __inline__ s32 pack_xy(s32 x, s32 y) { return (y << 10) | x; }
static __inline__ u32 pack_texture(s32 component, s32 on, s32 mode) { return (on << 16) | (component << 8) | mode | 0xC9000000; }

static inline void scissor(GuState *g, u32 start, s32 edge) {
    u32 *p = g->cur;
    *p = start | 0xD4000000;
    ++p;
    p[0] = edge | 0xD5000000;
    p[1] = 0x15000000;
    p[2] = edge | 0x16000000;
    g->cur = p + 3;
}

void gu_set_context_state(GuState *g, u32 state, s64 wide) {
    s32 value = (s32)wide;
    switch (state) {
#define EMIT(n, c) case n: { u32 *p = g->cur; *p++ = (u32)value | c; g->cur = p; return; }
        EMIT(0, 0x22000000) EMIT(1, 0x23000000)
        case 2:
            if (value) {
                g->enabled = 1;
                scissor(g, pack_xy(g->x0, g->y0), pack_xy(g->x1, g->y1));
            } else {
                g->enabled = 0;
                scissor(g, 0, pack_xy(g->width - 1, g->height - 1));
            }
            return;
        EMIT(3, 0x24000000) EMIT(4, 0x21000000) EMIT(5, 0x1D000000) EMIT(6, 0x20000000)
        EMIT(7, 0x1F000000) EMIT(8, 0x1C000000) EMIT(9, 0x1E000000) EMIT(10, 0x17000000)
        EMIT(11, 0x18000000) EMIT(12, 0x19000000) EMIT(13, 0x1A000000) EMIT(14, 0x1B000000)
        EMIT(15, 0x25000000) EMIT(16, 0x26000000) EMIT(17, 0x27000000) EMIT(18, 0x28000000)
        EMIT(19, 0x51000000) EMIT(20, 0x38000000)
        case 21: {
            u32 cmd;
            u32 *p;
            if (value) g->texEnable = 1;
            else g->texEnable = 0;
            cmd = pack_texture(g->texComp, g->texEnable, g->texMode);
            p = g->cur;
            *p++ = cmd;
            g->cur = p;
            break;
        }
        default:
            return;
    }
}