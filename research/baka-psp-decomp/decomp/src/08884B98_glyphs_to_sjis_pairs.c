extern s32 glyph_index_to_sjis(u16);

s32 glyphs_to_sjis_pairs(u16 *dst, u16 *src, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        s32 c = glyph_index_to_sjis(src[i]);
        if ((u16)c == 0xFFFF) {
            return 0;
        }
        *dst++ = ((c & 0xFF00) >> 8) | ((c & 0xFF) << 8);
    }
    return 1;
}
