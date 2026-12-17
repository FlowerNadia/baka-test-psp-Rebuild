typedef struct {u16 first, last, index;} CharRange;
extern CharRange sjis_glyph_ranges[];
u16 glyph_to_extra_sjis(s32);

u16 glyph_index_to_sjis(u16 arg) {
    s32 c = arg;
    u16 result = 0xFFFF;
    s32 i, j;
    if (c >= 0xD98) {
        return 0xFFFF;
    }
    if (c >= 0xD80) {
        return glyph_to_extra_sjis(c);
    }
    if (c >= 0x249) {
        c = (c - 0x249) & 0xFFFF;
        result = (u16)(((c / 188) << 8) + (c % 188) + 0x8940);
        if ((result & 255) >= 127) {
            return (u16)(result + 1);
        }
        return result;
    }
    for (i = 0; i < 20; i = j) {
        j = i + 1;
        if (c < sjis_glyph_ranges[j].index) {
            result = (u16)(c - sjis_glyph_ranges[i].index + sjis_glyph_ranges[i].first);
            break;
        }
    }
    return result;
}
