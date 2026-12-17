s32 mfci_parse_hex_digits(u8 *p, u8 **end, s32 base) {
    s32 n = 0;
    for (;;) {
        s32 d;
        union { u8 u; s8 s; } c;
        c.u = *p;
        if (c.u >= '0' && c.u <= '9') {
            d = c.s - '0';
        } else if (c.u >= 'a' && c.u <= 'f') {
            d = c.s - 'a' + 10;
        } else if (c.u >= 'A' && c.u <= 'F') {
            d = c.s - 'A' + 10;
        } else {
            break;
        }
        n *= base;
        n += d;
        p++;
    }
    *end = p;
    return n;
}