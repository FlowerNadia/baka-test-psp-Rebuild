extern void memset(void *, s32, s32);
typedef struct {
    u8 p[12];
    s8 enabled;
    u8 p2[0x203];
    s32 a;
    u8 p3[4];
    s32 saved;
    u8 p4[0x40];
    s32 b;
    s16 c, d, e, f;
} Init;

void aix_init_single_track_fallback(Init *p) {
    s32 x = p->saved;
    memset(p, 0, 0x280);
    p->saved = x;
    p->enabled = 1;
    p->a = 1;
    p->b = 1;
    p->c = 0;
    p->e = 0;
    p->f = 0;
    p->d = 1;
}