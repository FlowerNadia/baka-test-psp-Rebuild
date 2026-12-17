s32 libc_round_decimal_digits(s32 p, s32 n) {
    u32 j;
    s8 *a, *b, c;
    if (n > 0) {
        j = n - 1;
        c = *(s8 *)(p + j);
        n = j;
        if (c >= 0x35) {
again:
            a = (s8 *)(p + j);
            j = n - 1;
            *a = 0x30;
            b = (s8 *)(j + p);
            n = j;
            c = *b;
            if ((s32)j > 0) {
                if (c == 0x39)
                    goto again;
            }
            if (c != 0x39) {
                *b = c + 1;
                goto success;
            }
            return 0;
        }
    }
success:
    return 1;
}