typedef struct {u32 a,b;u32 *commands;} Gu;
extern Gu *D_08AE9C88;

static inline void emit(Gu *g, u32 cmd) {
    u32 *p = g->commands;
    *p++ = cmd;
    g->commands = p;
}

void gu_copy_and_load_clut(s32 n, const u32 *src) {
    Gu *g = D_08AE9C88;
    u32 *p = g->commands;
    u32 base = (((u32)p + 7) | 15) + 1;
    u32 end = base + n * 32;
    u32 hi = (end >> 24) & 15;
    u32 lo = end & 0xffffff;
    s32 i;

    p[0] = 0x10000000 | (hi << 16);
    p[1] = 0x08000000 | lo;
    g->commands = (u32 *)end;
    for (i = 0; i < n * 8; ++i)
        ((u32 *)base)[i] = src[i];

    emit(g, 0xb1000000 | (((base >> 24) & 15) << 16));
    p = g->commands;
    p[0] = 0xb0000000 | (base & 0xffffff);
    p[1] = 0xc4000000 | n;
    g->commands = p + 2;
}
