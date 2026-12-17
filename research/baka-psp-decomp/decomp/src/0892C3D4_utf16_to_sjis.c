extern u32 utf16_decode_advance(const u8 **);
extern void jis_encode_sjis_advance(u8 **, u16);
extern u16 jis_replacement_code;
extern u16 *unicode_to_jis_table;
static inline u32 mapchar(u32 code) { u16 fallback = jis_replacement_code; u32 value; if (code <= 0xffff) { value=unicode_to_jis_table[code]; if (value) return value; } return fallback; }
s32 utf16_to_sjis(u8 *dst, u32 size, const u8 *src) {
    u8 buf[16];
    u8 * volatile out;
    u32 count = 0;
    u32 code, n;
    u16 ch;
    u8 *p;
    if (!size) return 0;
    --size;
    while ((code = utf16_decode_advance(&src)) != 0) {
        out = buf;
        ch = mapchar(code);
        if (ch == 0) break;
        jis_encode_sjis_advance((u8 **)&out, ch);
        n = out - buf;
        if (size < n) break;
        size -= n;
        p = buf;
        while (n--) *dst++ = *p++;
        ++count;
    }
    *dst = 0;
    return count;
}