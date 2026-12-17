s32 runtime_write_array_cookie(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 off) {
    volatile s32 *p;
    if (off) {
        p = (volatile s32 *)(a - off);
        p[0] = b;
        p[1] = ~c;
    }
    return 0;
}
