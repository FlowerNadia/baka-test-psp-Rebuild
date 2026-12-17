typedef struct {
    s16 *buf;        /* 0x000 */
    u8 pad04[0x1A0];
    s32 f1A4;        /* 0x1A4 */
    u8 pad1A8[4];
    s32 n;           /* 0x1AC */
    void *f1B0;      /* 0x1B0 */
    void *f1B4;      /* 0x1B4 */
    u8 pad1B8[0x30];
    u8 w[0x3C];      /* 0x1E8 */
    u8 a[0x200];     /* 0x224 */
    u8 b[0x300];     /* 0x424 */
} Dec;
extern void ahx_decode_subband_triplets(void*,void*,void*,void*,s32,s16*,s32);
extern void ahx_synthesize_32(void*,s16*,s32,s16*);

s32 ahx_decode_pcm_block(Dec *p, s16 *out) {
    if (__builtin_expect(p->n != 12, 0)) {
        ahx_decode_subband_triplets(p->f1B0, p->w, p->a, p->b, p->n >> 2, p->buf, p->f1A4);
        {
            s16 *buf = p->buf;
            ahx_synthesize_32(p->f1B4, buf, 0, out);
        }
        ahx_synthesize_32(p->f1B4, p->buf + 32, 0, out + 32);
        ahx_synthesize_32(p->f1B4, p->buf + 64, 0, out + 64);
        p->n++;
        return 0x60;
    }
    return 0;
}