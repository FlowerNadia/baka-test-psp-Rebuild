void bmp_convert_bgr24_rows(u8 *dst, u8 *src, s32 w, s32 h) {
    s32 pitch = w * 4 + 15;
    s32 last = h - 1;
    pitch = __builtin_allegrex_ins(pitch, 0, 0, 4);
    u8 *row = dst + pitch * last;
    s32 spitch = w * 3 + 3;
    spitch = __builtin_allegrex_ins(spitch, 0, 0, 2);
    s32 x, y;
    if (h < 0) {
        row = dst;
        h = -h;
        pitch = -pitch;
    }
    for (y = 0; y < h; y++) {
        u8 *s = src;
        u8 *d = row;
        for (x = 0; x < w; x++) {
            d[0] = s[2];
            d[1] = s[1];
            d[2] = s[0];
            d[3] = 0xFF;
            s += 3;
            d += 4;
        }
        src += spitch;
        row -= pitch;
    }
}
