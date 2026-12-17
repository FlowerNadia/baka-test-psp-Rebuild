typedef struct {
    s8 used;
    s8 unk1;
    s8 streams;
    s8 channels;
    u8 pad4[12];
    s32 adxt[32];
    u8 pad90[0x1E4];
    s32 mode;
} AudioSlot;

extern s32 adxt_create_player(s32, void *, s32);
extern s32 adxt_create_mono_player(void *, s32);

static inline s32 dup_s32(s32 x, s32 k, void *p) {
    if (p == 0) {
        s32 t = x ^ k;
        return t ^ k;
    } else {
        s32 t = x + k;
        return t - k;
    }
}

s32 aixp_prepare_track_handles(AudioSlot *a, void *work, s32 worksize, s32 *buffers, s32 n) {
    u8 *cur = (u8 *)work + 63;
    s32 left;
    s32 i;
    s32 chunk;

    cur = (u8 *)__builtin_allegrex_ins((u32)cur, 0, 0, 6);
    left = worksize - (s32)(cur - (u8 *)work);

    if (n > 0) {
        s32 raw = a->channels;
        if (n < raw) {
            return -1;
        }
        i = 0;
        if (raw > 0) {
            s32 count = dup_s32(raw, n, buffers);
            s32 r = raw & 3;
            s32 cond;
            if (__builtin_expect(raw >= 2, 0)) {
                if (!r) {
                    goto bulk;
                }
                if (r >= 2) {
                    if (r >= 3) {
                        a->adxt[i] = buffers[i];
                        i++;
                    }
                    a->adxt[i] = buffers[i];
                    i++;
                }
            }
            a->adxt[i] = buffers[i];
            i++;
            cond = (i < count);
            if (cond) {
            bulk:
                {
                    s32 *src = (s32 *)(((u32)i * 4) + (u32)buffers);
                    s32 *dst = (s32 *)((((u32)i * 4) + (u32)a) + 0x1C);
                    do {
                        dst[-3] = src[0];
                        i += 4;
                        cond = (i < count);
                        dst[-2] = src[1];
                        dst[-1] = src[2];
                        dst[0] = src[3];
                        src += 4;
                        dst += 4;
                    } while (cond);
                }
            }
        }
    } else {
        if (a->mode == 1) {
            chunk = 0x4100;
        } else if (n == 0) {
            chunk = a->streams * 0x40C0 + 0x40;
        } else {
            chunk = a->streams * 0x40C0 + 0x40;
        }
        for (i = 0; i < a->channels; i++) {
            void *ptr;
            left -= chunk;
            ptr = cur;
            cur += chunk;
            if (left < 0) {
                return -1;
            }
            if (__builtin_expect(a->mode == 1, 0)) {
                a->adxt[i] = adxt_create_mono_player(ptr, chunk);
                if (a->adxt[i] == 0) {
                    return -1;
                }
            } else {
                a->adxt[i] = adxt_create_player(a->streams, ptr, chunk);
                if (a->adxt[i] == 0) {
                    return -1;
                }
            }
        }
    }
    return 0;
}
