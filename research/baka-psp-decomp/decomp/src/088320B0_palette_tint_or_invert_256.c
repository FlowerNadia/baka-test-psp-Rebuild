void *libc_copy_bytes(void *, const void *, u32);
extern f32 palette_tint_coefficients[][6];

void palette_tint_or_invert_256(u32 *src, u32 *dst, u8 mode) {
    s32 i;
    if (!mode || mode >= 6) {
        libc_copy_bytes(dst, src, 0x400);
        return;
    }
    if (mode == 4) {
        for (i = 0; i < 256; i++, src++, dst++) {
            u32 c = *src;
            u32 gb = ((255 - ((c >> 8) & 255)) << 8) | ((255 - ((c >> 16) & 255)) << 16);
            u32 ar = ((c >> 24) << 24) | (255 - (c & 255));
            *dst = gb | ar;
        }
    } else {
        for (i = 0; i < 256; i++, src++, dst++) {
            u32 c = *src;
            if (c) {
                u32 a = (c >> 24) << 24;
                f32 f = (f32)(u32)(c & 255) * palette_tint_coefficients[mode][0] +
                        (f32)(u32)((c >> 8) & 255) * palette_tint_coefficients[mode][1] +
                        (f32)(u32)((c >> 16) & 255) * palette_tint_coefficients[mode][2];
                u32 gb = ((u32)(f * palette_tint_coefficients[mode][4]) << 8) |
                         ((u32)(f * palette_tint_coefficients[mode][5]) << 16);
                u32 ar;
                *dst = gb | (ar = a | (u32)(f * palette_tint_coefficients[mode][3]));
            } else {
                *dst = 0;
            }
        }
    }
}
