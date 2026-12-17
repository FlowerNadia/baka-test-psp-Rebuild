void cpk_xor_table(u8 *p, u32 n) {
    u8 *cur = p;
    s32 key = 0x655F;
    u32 i = 0;
    s32 mul;
    s32 rem;
    s32 cond;
    if (n == 0) {
        return;
    }
    mul = 0x4115;
    rem = n & 3;
    if (__builtin_expect(n >= 2, 0)) {
        if (rem == 0) goto loop4;
        if (rem < 2) goto step1;
        if (rem < 3) goto step2;
        {
            u32 v = *p;
            v ^= key;
            *p = v;
        }
        key *= mul;
        i = 1;
        cur = p + 1;
    step2:
        *cur ^= key;
        key *= mul;
        i++;
        cur++;
    }
step1:
    *cur ^= key;
    key *= mul;
    cur++;
    i++;
    cond = (i < n);
    if (!cond) {
        return;
    }
loop4:
    do {
        cur[0] ^= key;
        key *= mul;
        cur[1] ^= key;
        key *= mul;
        cur[2] ^= key;
        key *= mul;
        cur[3] ^= key;
        key *= mul;
        i += 4;
        cur += 4;
        cond = (i < n);
    } while (__builtin_expect(cond, 1));
}
