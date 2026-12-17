#define HIDE_NZ(x, cond) do { \
    if ((cond) < 0) { u32 _a = (x) ^ (u32)(cond); (x) = _a ^ (u32)(cond); } \
    else { u32 _b = (x) + (u32)(cond); (x) = _b - (u32)(cond); } \
} while (0)
#define HEX(c,d,fail) if((u8)((c)-'0')<10)d=(c)-'0';else if((u8)((c)-'a')<6)d=(c)-'a'+10;else if((u8)((c)-'A')<6)d=(c)-'A'+10;else goto fail;
u32 cri_mem_io_parse_hex(const u8 *s, s32 n, s32 *used) {
    u32 v = 0;
    s32 i = 0;
    s32 odd;
    s8 d;
    u32 c;
    if (n > 0) {
        odd = n & 1;
        if (__builtin_expect(n >= 2, 0)) goto check_odd;
    peel:
        c = s[0];
        HIDE_NZ(c, (s32)used);
        HEX(c, d, done);
        i++;
        v = (v << 4) + (d & 15);
        c = (i < n);
        if (!c) goto done;
    loop:
        do {
            c = s[i];
            HIDE_NZ(c, (s32)used);
            HEX(c, d, done);
            i++;
            v = (v << 4) + (d & 15);
            c = s[i];
            HIDE_NZ(c, (s32)used);
            HEX(c, d, done);
            i++;
            v = (v << 4) + (d & 15);
            c = (i < n);
        } while (c);
        if ((((u32)used | 256) & 255) != ((u32)used & 255)) goto peel;
    }
done:
    *used = i;
    return v;
check_odd:
    if (__builtin_expect(!odd, 1)) goto loop;
    goto peel;
}
