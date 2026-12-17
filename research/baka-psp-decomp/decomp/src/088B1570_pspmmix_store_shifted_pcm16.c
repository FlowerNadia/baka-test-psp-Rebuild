void pspmmix_store_shifted_pcm16(s32 *dst, const s16 *src, s32 shift, s32 count) {
    do {
        s32 a, b;
        __builtin_allegrex_cache(0x18, dst);
        a = src[0]; b = src[1]; a >>= shift; b >>= shift; dst[0] = a; dst[1] = b;
        a = src[2]; b = src[3]; a >>= shift; b >>= shift; dst[2] = a; dst[3] = b;
        a = src[4]; b = src[5]; a >>= shift; b >>= shift; dst[4] = a; dst[5] = b;
        a = src[6]; b = src[7]; a >>= shift; b >>= shift; dst[6] = a; dst[7] = b;
        a = src[8]; b = src[9]; a >>= shift; b >>= shift; dst[8] = a; dst[9] = b;
        a = src[10]; b = src[11]; a >>= shift; b >>= shift; dst[10] = a; dst[11] = b;
        a = src[12]; b = src[13]; a >>= shift; b >>= shift; dst[12] = a; dst[13] = b;
        a = src[14]; b = src[15]; a >>= shift; b >>= shift; dst[14] = a; dst[15] = b;
        src += 16;
        dst += 16;
    } while (--count);
}
