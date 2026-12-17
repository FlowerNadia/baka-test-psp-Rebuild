extern char *D_0895E6C8, *D_0895E6CC;
extern s32 libc_memcmp(const void *, const void *, s32);

typedef struct {
    s16 format;
    s16 channels;
    s32 rate;
    s32 bytes;
    s16 align;
    s16 bits;
    s32 extra;
} Wave;

s32 wave_parse_pcm_chunks(u8 *p, s32 n, s16 *off, s8 *type, s8 *bits, s8 *align, s8 *channels, s32 *rate, s32 *samples, s32 *kind, s16 *mode) {
    Wave h;
    s32 i, len;

    for (i = 0; i < n; i++) {
        if (libc_memcmp(p + i, D_0895E6C8, 4) == 0) {
            break;
        }
    }
    if (i == n) {
        return -1;
    }
    __builtin_memcpy(&h, p + i + 8, 20);
    if (h.format >= 2) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        if (libc_memcmp(p + i, D_0895E6CC, 4) == 0) {
            break;
        }
    }
    if (i == n) {
        return -1;
    }
    len = p[i + 4] | (p[i + 5] << 8) | (p[i + 6] << 16) | (p[i + 7] << 24);
    *off = i + 8;
    *type = -1;
    *rate = h.rate;
    *channels = h.channels;
    *bits = h.bits;
    *align = h.align;
    *samples = len / *align;
    *kind = 1;
    if (*bits == 16) {
        *mode = 0;
    } else if (*bits == 8) {
        *mode = 1;
    } else if (*bits == 4) {
        *align = *channels * 2;
        *kind = 4;
        *samples = (len / 2) / *channels;
        *bits = 16;
        *mode = 2;
    }
    if (*bits == 0) return -1;
    if (*align == 0) return -1;
    if (*channels != 1 && *channels != 2) return -1;
    if (*rate == 0) return -1;
    return 0;
}
