s32 psp_fstat_char_device_stub(s32 unused, s32 *p) {
    union {
        u64 d;
        struct {
            s32 lo;
            s32 hi;
        } s;
    } u;
    u.s.lo = unused;
    u.s.hi = 0x2000;
    p[1] = u.s.hi;
    return 0;
}