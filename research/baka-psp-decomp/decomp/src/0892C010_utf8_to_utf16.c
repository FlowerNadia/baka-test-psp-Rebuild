extern u32 func_0892BBB0(const u8 **);
extern void utf16_encode_advance(u16 **, u32);
s32 utf8_to_utf16(u16 *dst, u32 size, const u8 *src) {
    u16 buf[8];
    u16 * volatile out;
    s32 count = 0;
    u32 code, n;
    s32 units;
    u16 *p;
    if (size < 2) return 0;
    size -= 2;
    while ((code = func_0892BBB0(&src)) != 0) {
        out = buf;
        utf16_encode_advance((u16 **)&out, code);
        units = out - buf;
        n = units * 2;
        if (size < n) break;
        size -= n;
        p = buf;
        while (units--) *dst++ = *p++;
        ++count;
    }
    *dst = 0;
    return count;
}
