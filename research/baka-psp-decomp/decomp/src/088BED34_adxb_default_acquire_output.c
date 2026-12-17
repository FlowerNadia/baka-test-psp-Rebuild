typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x20];
    void *f3C;
    s32 f40;
    u8 pad44[0x44];
    s32 f88;
    s32 f8C;
} S_BE;

void *adxb_default_acquire_output(S_BE *p, s32 *a, s32 *b, s32 *c) {
    *a = p->f8C;
    *b = p->f40 - p->f8C;
    *c = p->f18 - p->f88;
    return p->f3C;
}
