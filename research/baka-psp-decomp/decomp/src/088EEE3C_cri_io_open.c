s32 cri_io_open(s32 *p, s32 a, s32 b, s32 c, s32 *out) {
    s32 r = -1;
    s32 (*cb)(s32, s32, s32, s32 *);
    *out = 0;
    cb = (s32 (*)(s32, s32, s32, s32 *))p[3];
    if (cb) {
        r = cb(a, b, c, out);
    }
    return r;
}
