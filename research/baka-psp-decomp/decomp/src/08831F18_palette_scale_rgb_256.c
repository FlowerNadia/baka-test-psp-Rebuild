extern f32 palette_rgb_scale_factors[][3];
extern void libc_copy_bytes(void *, const void *, s32);

void palette_scale_rgb_256(u32 *src, u32 *dst, u8 mode) {
    s32 i;
    u32 p, g, a;
    f32 f;
    u32 r;
    if (!mode || mode >= 3) {
        libc_copy_bytes(dst, src, 0x400);
        return;
    }
    for (i = 0; i < 256; i++) {
        p = *src;
        g = (((u32)(((p >> 8) & 255) * palette_rgb_scale_factors[mode][1]) << 8) |
             ((u32)(((p >> 16) & 255) * palette_rgb_scale_factors[mode][2]) << 16));
        f = (f32)(p & 255) * palette_rgb_scale_factors[mode][0];
        if (f < 2147483648.0f) {
            r = (s32)f;
            a = ((p >> 24) << 24) | r;
            g = g | a;
        } else {
            r = (s32)(f - 2147483648.0f) + 0x80000000;
            a = ((p >> 24) << 24) | r;
            g = g | a;
        }
        *dst = g;
        src++;
        dst++;
    }
}
