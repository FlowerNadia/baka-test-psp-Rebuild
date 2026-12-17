void ahx_window_sum32_wrap_after_15(s16 *a, s16 *b, s16 *out) {
    s32 top = 32767, hi = 0x3fff800, lo = (s32)0xfc000000;
    s16 *base = a;
    s32 n = 32;
    do {
        s32 sum;
        a = base;
        sum = *b++ * *a; a += 96;
        base++;
        sum += *b++ * *a; a += 32;
        sum += *b++ * *a; a += 96;
        sum += *b++ * *a; a += 32;
        sum += *b++ * *a; a += 96;
        sum += *b++ * *a; a += 32;
        sum += *b++ * *a; a += 96;
        sum += *b++ * *a; a += 32;
        sum += *b++ * *a; a += 96;
        sum += *b++ * *a; a += 32;
        sum += *b++ * *a; a += 96;
        sum += *b++ * *a; a += 32;
        sum += *b++ * *a; a += 96;
        sum += *b++ * *a; a += 32;
        sum += *b++ * *a; a += -928;
        sum += *b++ * *a;
        if (sum > hi) *out++ = top;
        else {
            a = (s16 *)(sum < lo);
            if (a) *out++ = -32768;
            else *out++ = sum >> 11;
        }
    } while (--n);
}