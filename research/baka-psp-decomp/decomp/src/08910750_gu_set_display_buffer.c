typedef struct {
    u32 pad[39];
    u32 mode, fb0, fb1;
    u32 rest[21];
} GC;

typedef struct {
    u32 pad0[9];
    u32 format;
    u32 pad1[5];
    u32 fb0, fb1;
    u32 pad2[2];
    GC ctx[5];
} GS;

extern GS D_08AE9C40;
extern void gu_configure_display_buffers(u32, u32, u32, u32, u32);

static inline void set_ctx(GC *p, u32 m, u32 w, u32 h) {
    p->mode = m;
    p->fb0 = w;
    p->fb1 = h;
}

void gu_set_display_buffer(u32 a, u32 b, u32 c, u32 d) {
    s32 i;
    gu_configure_display_buffers(D_08AE9C40.format, a, b, c, d);
    for (i = 0; i < 5; i++) {
        set_ctx(&D_08AE9C40.ctx[i], D_08AE9C40.format, D_08AE9C40.fb0, D_08AE9C40.fb1);
    }
}
