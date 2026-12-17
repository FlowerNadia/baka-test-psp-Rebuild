typedef struct FSource { s32 pad[4]; s32 exponent; u32 data[1]; } FSource;
extern f64 __divdf3(f64, f64);
typedef union DoubleBits { f64 value; u32 words[2]; } DoubleBits;

static __attribute__((noinline)) s32 decimal_count_leading_zeros(s32 arg0) {
    s32 n = 0, v = arg0;
    if (!(v & 0xffff0000)) { n = 16; v <<= 16; }
    if (!(v & 0xff000000)) { n += 8; v <<= 8; }
    if (!(v & 0xf0000000)) { n += 4; v *= 16; }
    if (!(v & 0xc0000000)) { n += 2; v *= 4; }
    if (!(v & 0x80000000)) { n++; if (!(v & 0x40000000)) return 32; }
    return n;
}

static __attribute__((noinline)) f64 decimal_bigint_normalized_double(FSource *p, s32 *exp) {
    DoubleBits out;
    u32 *base = p->data, *x = base + p->exponent, *ptr;
    u32 hi, lo, next;
    s32 n, shift;
    ptr = --x; hi = *ptr; n = decimal_count_leading_zeros(hi); *exp = 32 - n;
    if (n < 11) {
        u32 first; shift = 11 - n;
        out.words[1] = (hi >> shift) | 0x3ff00000;
        first = 0; if (base < ptr) first = *--ptr;
        out.words[0] = (hi << (n + 21)) | (first >> shift);
        return out.value;
    }
    lo = 0; if (base < ptr) { ptr = --x; lo = *ptr; }
    n -= 11;
    if (n != 0) {
        shift = 32 - n;
        out.words[1] = (hi << n) | 0x3ff00000 | (lo >> shift);
        next = 0; if (base < x) next = *--ptr;
        out.words[0] = (lo << n) | (next >> shift);
        return out.value;
    }
    out.words[1] = hi | 0x3ff00000; out.words[0] = lo;
    return out.value;
}

f64 decimal_bigint_ratio(FSource *a, FSource *b) {
    DoubleBits x, y;
    s32 ea, eb, d;
    f64 ta = decimal_bigint_normalized_double(a, &ea);
    s32 ka = ea;
    x.value = ta;
    y.value = decimal_bigint_normalized_double(b, &eb);
    d = (ka - eb) + ((a->exponent - b->exponent) << 5);
    if (d > 0) {
        x.words[1] += d * 0x100000;
    } else {
        d = -d;
        y.words[1] += d * 0x100000;
    }
    return __divdf3(x.value, y.value);
}
