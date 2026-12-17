s32 jis_check_double_byte_code(u16 a) {
    u32 top = a >> 15;
    u32 h = __builtin_allegrex_ext(a, 8, 7);
    u32 l = a & 0x7F;
    if (h < 0x21 || h > 0x7E || l < 0x21 || l > 0x7E) {
        return 0;
    }
    if (top) {
        if (h == 0x22 || h == 0x26 || h == 0x27 || (h >= 0x29 && h <= 0x2B) || (h >= 0x30 && h <= 0x6D)) {
            return 0;
        }
    }
    return 1;
}
