extern u32 utf8_replacement_codepoint;

u32 utf8_decode_codepoint(u32 res) {
    const u8 **pp = (const u8 **)res;
    const u8 *p = *pp;
    u32 c = *p++;

    if ((s8)c < 0) {
        if ((u8)(c - 0xC2) >= 0x33) {
            res = utf8_replacement_codepoint;
        } else {
            u32 limit = 0x40;
            res = c & 0x7F;
            do {
                res = (res & (limit - 1)) << 6;
                res |= *p++ & 0x3F;
                limit <<= 5;
            } while (res >= limit);
        }
    } else {
        res = c;
    }

    *pp = p;
    return res;
}