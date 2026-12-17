extern u32 utf8_replacement_codepoint;
void utf8_encode_advance(u8 **out, u32 c) {
    u8 *p = *out;
    if (c > 0x10FFFFU) {
        c = utf8_replacement_codepoint;
    } else if (c >= 0xD800U && c <= 0xDFFFU) {
        c = utf8_replacement_codepoint;
    }
    if (c < 0x80U) {
        *p++ = (u8)c;
    } else {
        u32 lim = 0x800U;
        s32 n = 1;
        u8 mask;
        u8 *q;
        while (c >= lim) {
            lim <<= 5;
            n++;
        }
        p += n + 1;
        mask = (1 << (7 - n)) - 1;
        q = p;
        while (n--) {
            *--q = (c & 0x3F) | 0x80;
            c >>= 6;
        }
        q[-1] = (~mask) | (c & (mask >> 1));
    }
    *out = p;
}