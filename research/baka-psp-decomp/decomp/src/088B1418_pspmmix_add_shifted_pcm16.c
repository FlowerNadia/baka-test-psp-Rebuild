void pspmmix_add_shifted_pcm16(s32 *dst, const s16 *src, s32 shift, s32 count) {
    do {
        s32 a, b, c, d;
        a = src[0]; b = src[1]; c = dst[0]; d = dst[1]; a >>= shift; b >>= shift; c += a; d += b; dst[0] = c; dst[1] = d;
        a = src[2]; b = src[3]; c = dst[2]; d = dst[3]; a >>= shift; b >>= shift; c += a; d += b; dst[2] = c; dst[3] = d;
        a = src[4]; b = src[5]; c = dst[4]; d = dst[5]; a >>= shift; b >>= shift; c += a; d += b; dst[4] = c; dst[5] = d;
        a = src[6]; b = src[7]; c = dst[6]; d = dst[7]; a >>= shift; b >>= shift; c += a; d += b; dst[6] = c; dst[7] = d;
        a = src[8]; b = src[9]; c = dst[8]; d = dst[9]; a >>= shift; b >>= shift; c += a; d += b; dst[8] = c; dst[9] = d;
        a = src[10]; b = src[11]; c = dst[10]; d = dst[11]; a >>= shift; b >>= shift; c += a; d += b; dst[10] = c; dst[11] = d;
        a = src[12]; b = src[13]; c = dst[12]; d = dst[13]; a >>= shift; b >>= shift; c += a; d += b; dst[12] = c; dst[13] = d;
        a = src[14]; b = src[15]; c = dst[14]; d = dst[15]; a >>= shift; b >>= shift; c += a; d += b; dst[14] = c; dst[15] = d;
        src += 16;
        dst += 16;
    } while (--count);
}
