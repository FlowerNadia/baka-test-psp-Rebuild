static __attribute__((noinline)) s32 decimal_count_leading_zeros(u32 arg0) {
    s32 n = 0;
    u32 v = arg0;
    if (!(v & 0xffff0000)) { n = 16; v <<= 16; }
    if (!(v & 0xff000000)) { n += 8; v <<= 8; }
    if (!(v & 0xf0000000)) { n += 4; v <<= 4; }
    if (!(v & 0xc0000000)) { n += 2; v <<= 2; }
    if (!(v & 0x80000000)) { n++; if (!(v & 0x40000000)) return 32; }
    return n;
}

typedef struct {
    s32 pad[4];
    s32 wds;
    u32 x[1];
} Bigint;

f64 decimal_bigint_normalized_double(Bigint *a, s32 *e) {
    u32 *xa, *xa0, w, y, z;
    s32 k;
    union { f64 d; u32 i[2]; } d;

    xa0 = a->x;
    xa = xa0 + a->wds;
    y = *--xa;
    k = decimal_count_leading_zeros(y);
    *e = 32 - k;
    if (k < 11) {
        d.i[1] = 0x3ff00000 | (y >> (11 - k));
        w = xa > xa0 ? *--xa : 0;
        d.i[0] = (y << (21 + k)) | (w >> (11 - k));
        goto ret_d;
    }
    z = xa > xa0 ? *--xa : 0;
    if (k -= 11) {
        d.i[1] = 0x3ff00000 | (y << k) | (z >> (32 - k));
        y = xa > xa0 ? *--xa : 0;
        d.i[0] = (z << k) | (y >> (32 - k));
    } else {
        d.i[1] = 0x3ff00000 | y;
        d.i[0] = z;
    }
ret_d:
    return d.d;
}
