typedef struct {
    s32 pad0[5];
    s32 pos;
    s32 pad18[5];
    s32 in;
    s32 out;
    s32 pad34[2];
    s32 step;
} Rcv;

void rcv_decimate_pcm16(Rcv *p, u16 *src, s32 *n, u16 *dst, s32 *count) {
    s32 lim = *count * p->step;
    s32 i = p->pos;
    s32 k = 0;
    if (*n < lim) {
        lim = *n;
    }
    while (i < lim) {
        *dst++ = src[i];
        i += p->step;
        k++;
    }
    p->pos = i - lim;
    p->in += lim;
    p->out += k;
    *n = lim;
    *count = k;
}
