u32 *gmo_modulate_rgba8(u32 *d, u32 *a, u32 *b) {
    u32 x = *a, y = *b;
    u32 g = __builtin_allegrex_ext(x, 16, 8) * __builtin_allegrex_ext(y, 16, 8);
    u32 m = __builtin_allegrex_ext(x, 8, 8) * __builtin_allegrex_ext(y, 8, 8);
    u32 l = (x & 255) * (y & 255);
    u32 h = (x >> 24) * (y >> 24);
    *d = ((h / 255) << 24) | ((g / 255) << 16) | ((m / 255) << 8) | (l / 255);
    return d;
}