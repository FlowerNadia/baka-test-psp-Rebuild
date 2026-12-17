typedef struct { u16 start, end, base; } CharRange;
extern CharRange sjis_glyph_ranges[];
extern u16 ascii_punctuation_glyphs[];
extern u16 sjis_lookup_extra_glyph(s32);

u16 sjis_to_glyph_index(u16 ch) {
    s32 c = ch;
    u16 ret = 0xFFFF;
    if (c >= 0x8140) {
        if (c >= 0x9873) {
            return sjis_lookup_extra_glyph(c);
        }
        if (c >= 0x849F && c <= 0x879C) {
            return 0xFFFF;
        }
        if (c >= 0x8900) {
            s32 v = c;
            if ((v & 0xFF) >= 0x80) {
                v = (u16)(v - 1);
            }
            ret = (((v - 0x8900) >> 8) * 188) + (v & 0xFF) + 0x209;
        } else {
            CharRange *r;
            ret = 0xFFFF;
            for (r = sjis_glyph_ranges; r->start != 0xFFFF; r++) {
                if (c < r->end) {
                    ret = c - r->start + r->base;
                    break;
                }
            }
        }
    } else {
        if (c >= 0x30 && c < 0x3A) {
            ret = c + 0x62;
        } else if ((c >= 0x41 && c < 0x5B) || (c >= 0x61 && c < 0x7B)) {
            if (c < 0x5B) {
                ret = c + 0x5B;
            } else {
                ret = c + 0x55;
            }
        } else if ((c >= 0x20 && c < 0x30) || (c >= 0x3A && c < 0x41) ||
                   (c >= 0x5B && c < 0x61) || (c >= 0x7B && c < 0x7F)) {
            if (c < 0x30) {
                ret = ascii_punctuation_glyphs[c - 0x20];
            } else if (c < 0x41) {
                ret = ascii_punctuation_glyphs[c - 0x3A];
            } else if (c < 0x61) {
                ret = ascii_punctuation_glyphs[c - 0x5B];
            } else if (c < 0x7F) {
                ret = ascii_punctuation_glyphs[c - 0x7B];
            }
        } else {
            ret = 0xFFFF;
        }
    }
    return ret;
}
