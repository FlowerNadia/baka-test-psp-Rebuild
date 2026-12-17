s32 cri_fs_write_hex8(u32 v, s32 out) {
    s32 i = 7;
loop:
    {
        u32 a = v & 15; v >>= 4;
        u32 b = v & 15; v >>= 4;
        u32 c = v & 15; v >>= 4;
        u32 d = v & 15;
        u8 x = a < 10 ? a + 48 : a + 55;
        u8 y = b < 10 ? b + 48 : b + 55;
        u8 z = c < 10 ? c + 48 : c + 55;
        u8 w = d < 10 ? d + 48 : d + 55;
        s32 j = i - 1, k = i - 2, l = i - 3;
        s8 *p = (s8 *)(out + i);
        s8 *q = (s8 *)(out + j);
        s8 *r = (s8 *)(out + k);
        s8 *t = (s8 *)(out + l);
        i -= 4;
        *p = x;
        v >>= 4;
        *q = y;
        *r = z;
        *t = w;
        if (i >= 0) goto loop;
    }
    return 8;
}
