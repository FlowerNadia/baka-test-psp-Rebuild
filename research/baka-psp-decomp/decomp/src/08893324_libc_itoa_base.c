extern char D_0895C6E8[];
extern char *libc_reverse_cstring(char *);

char *libc_itoa_base(s32 n, char *out, u32 base) {
    s32 neg = n < 0;
    u32 v = (neg && base == 10) ? (u32)-n : (u32)n;
    s32 i = 0;

    do {
        out[i++] = D_0895C6E8[v % base];
        v /= base;
    } while (v != 0);

    if (neg) {
        out[i++] = '-';
    }
    out[i] = '\0';
    return libc_reverse_cstring(out);
}
