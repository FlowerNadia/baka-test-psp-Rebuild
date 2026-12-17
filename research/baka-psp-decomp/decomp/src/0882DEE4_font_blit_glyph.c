extern s32 font18_remap_enabled;

extern void blit_18x18_paletted_or(u8 *, void *, s16, s16, u8);
extern void expand_font16_palette(u8 *, void *, s16, s16, u8);
extern void blit_14x14_paletted_or(u8 *, void *, s16, s16, u8);
extern void blit_24x24_paletted_or(u8 *, void *, s16, s16, u8);

void font_blit_glyph(u16 glyph, u8 *src, void *dst, s32 arg3, s16 arg4, u8 fontSize, u8 flag) {
    u8 *p;
    s16 y;
    s32 id;

    if (fontSize == 18) {
        id = glyph;
        if (font18_remap_enabled != 0) {
            switch (glyph) {
                case 0xD80: id = 0xD81; break;
                case 0x001: id = 0xD82; break;
                case 0x002: id = 0xD83; break;
                case 0x023: id = 0xD84; break;
                case 0x024: id = 0xD85; break;
                case 0x029: id = 0xD86; break;
                case 0x02A: id = 0xD87; break;
                case 0x01B: id = 0xD89; break;
                case 0x0D0: id = 0xD8A; break;
                case 0x0D2: id = 0xD8B; break;
                case 0x0D4: id = 0xD8C; break;
                case 0x0D6: id = 0xD8D; break;
                case 0x0D8: id = 0xD8E; break;
                case 0x0F2: id = 0xD8F; break;
                case 0x112: id = 0xD90; break;
                case 0x114: id = 0xD91; break;
                case 0x116: id = 0xD92; break;
                case 0x11D: id = 0xD93; break;
                case 0x123: id = 0xD94; break;
                case 0x125: id = 0xD95; break;
                case 0x127: id = 0xD96; break;
                case 0x129: id = 0xD97; break;
                case 0x12B: id = 0xD98; break;
                case 0x145: id = 0xD99; break;
                case 0x165: id = 0xD9A; break;
                case 0x167: id = 0xD9B; break;
                case 0x169: id = 0xD9C; break;
                case 0x170: id = 0xD9D; break;
            }
        }
        if (id >= 0xD98) {
            return;
        }
    } else {
        id = glyph;
    }

    if ((flag != 0 && arg3 >= 3) || (flag == 0 && arg3 >= 5)) {
        arg3 = 0;
    }

    switch (fontSize) {
        case 18:
            y = (arg4 - 18) >> 1;
            if (flag != 0) {
                p = src + id * 0xA2 + 2;
            } else {
                p = src + id * 0x5C;
            }
            blit_18x18_paletted_or(p, dst, arg3, y, flag);
            break;
        case 16:
            y = (arg4 - 16) >> 1;
            if (flag != 0) {
                y /= 2;
                p = src + id * 0x80;
            } else {
                p = src + id * 0x40;
            }
            expand_font16_palette(p, dst, arg3, y, flag);
            break;
        case 14:
            y = (arg4 - 14) >> 1;
            if (flag != 0) {
                p = src + id * 0x62 + 2;
            } else {
                p = src + id * 0x38;
            }
            blit_14x14_paletted_or(p, dst, arg3, y, flag);
            break;
        case 24:
            y = (arg4 - 24) >> 1;
            if (flag != 0) {
                y /= 2;
                p = src + id * 0x120;
            } else {
                p = src + id * 0x90;
            }
            blit_24x24_paletted_or(p, dst, arg3, y, flag);
            break;
    }
}
