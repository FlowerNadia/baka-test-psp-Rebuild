typedef struct {
    s16 f0, f2;
    s8 f4; u8 f5;
    s8 f6; u8 f7;
    s8 f8; u8 f9;
    s8 fa; u8 fb;
} Rec;
static inline s32 r16(u8 *p) { return p[1] | (p[0] << 8); }
void adx_read_channel_extension(u8 *p, Rec *q) {
    q->f0 = r16(p); p += 2;
    if (q->f0 > 0) q->f2 = r16(p);
    p += 2;
    q->f4 = *p++; if (q->f4 > 0) q->f5 = *p; p++;
    q->f6 = *p++; if (q->f6 > 0) q->f7 = *p; p++;
    q->f8 = *p++; if (q->f8 > 0) q->f9 = *p; p++;
    q->fa = *p++; if (q->fa > 0) q->fb = *p; p++;
}
