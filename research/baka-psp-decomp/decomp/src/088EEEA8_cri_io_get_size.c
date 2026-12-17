typedef s32 (*CbFn)(s32, void *);
typedef union {
    s64 v;
    CbFn cb;
} Out64;

s32 cri_io_get_size(CbFn *a, s32 b, Out64 *c) {
    s32 r = -1;
    CbFn cb;
    c->v = -1;
    cb = a[5];
    if (cb != NULL) {
        r = cb(b, c);
    }
    return r;
}
