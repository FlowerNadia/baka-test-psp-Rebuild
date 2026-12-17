extern u32 utf16_replacement_codepoint;

u32 utf16_decode_advance(u16 **in) {
    u16 *p = *in;
    u32 a = *p++;
    u32 r;
    if ((u16)(a - 0xD800) < 0x400) {
        u32 b = *p++;
        if ((u16)(b - 0xDC00) < 0x400) {
            r = (((a & 0x3FF) << 10) | (b & 0x3FF)) + 0x10000;
        } else {
            r = utf16_replacement_codepoint;
        }
    } else if ((u16)(a - 0xDC00) < 0x400) {
        r = utf16_replacement_codepoint;
    } else {
        r = a;
    }
    *in = p;
    return r;
}
