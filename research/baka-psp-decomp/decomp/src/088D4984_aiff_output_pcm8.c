typedef struct {
    u8 pad0[4];
    s32 state;
    void *decoder;
    u8 padC[2];
    s8 channels;
    u8 padF[0x39];
    u32 src;
    s32 count;
    u8 pad50[0xC];
    s16 *dst;
    s32 capacity;
    s32 stride;
    s32 pos;
    s32 available;
    s32 other;
    u8 pad74[4];
    s32 (*get)(void *, s32 *, s32 *, s32 *);
    void *getctx;
    void (*done)(void *, s32, s32);
    void *donectx;
    u8 pad88[8];
    s32 written;
    s32 bytes;
} AudioConvert;

extern s32 adx_decode_job_get_state(void *);

void aiff_output_pcm8(AudioConvert *a) {
    u32 src = a->src;
    if (a->state == 1) {
        if (adx_decode_job_get_state(a->decoder) == 0) {
            s32 n, j;
            s16 *left, *right;
            a->get(a->getctx, &a->pos, &a->available, &a->other);
            n = a->capacity - a->pos;
            n = n > a->available ? a->available : n;
            n = n > a->count ? a->count : n;
            left = a->dst + a->pos;
            if (a->channels == 2) {
                right = a->dst + (a->stride + a->pos);
                for (j = 0; j < n; j++) {
                    left[j] = *(u8 *)((j << 1) + src) << 8;
                    right[j] = *(u8 *)((j << 1) + src + 1) << 8;
                }
            } else {
                for (j = 0; j < n; j++) {
                    left[j] = *(u8 *)(src + j) << 8;
                }
            }
            a->state = 2;
            a->bytes = n * a->channels;
            a->written = n;
        }
    }
    if (a->state == 2) {
        a->done(a->donectx, a->bytes, a->written);
        a->state = 3;
    }
}