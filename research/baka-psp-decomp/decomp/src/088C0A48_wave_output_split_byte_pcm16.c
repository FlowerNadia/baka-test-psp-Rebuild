typedef struct AudioConvert {
    s32 pad0;
    s32 state;
    void *decoder;
    u8 padC[2];
    s8 channels;
    u8 padF[0x39];
    u8 *src;
    s32 count;
    u8 pad50[12];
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

void wave_output_split_byte_pcm16(AudioConvert *a) {
    u8 *src = a->src;

    if (a->state == 1) {
        if (adx_decode_job_get_state(a->decoder) == 0) {
            s32 n, i;
            s16 *left, *right;
            void *ctx = a->getctx;

            a->get(ctx, &a->pos, &a->available, &a->other);
            n = a->capacity - a->pos;
            n = n > a->available ? a->available : n;
            n = n > a->count ? a->count : n;
            left = a->dst + a->pos;
            if (a->channels == 2) {
                right = a->dst + (a->stride + a->pos);
                for (i = 0; i < n; i++) {
                    left[i] = (src[i * 4 + 2] << 8) | src[i * 4];
                    right[i] = (src[i * 4 + 3] << 8) | src[i * 4 + 1];
                }
            } else {
                for (i = 0; i < n; i++) {
                    left[i] = (src[i * 2 + 1] << 8) | src[i * 2];
                }
            }
            a->state = 2;
            a->bytes = n * a->channels * 2;
            a->written = n;
        }
    }
    if (a->state == 2) {
        a->done(a->donectx, a->bytes, a->written);
        a->state = 3;
    }
}
