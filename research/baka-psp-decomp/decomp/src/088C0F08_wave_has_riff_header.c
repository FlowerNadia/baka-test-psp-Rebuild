extern char D_0894DE8C[], D_0894DE94[];
extern s32 libc_memcmp(void *, void *, s32);

s32 wave_has_riff_header(void *p) {
    if (libc_memcmp(p, D_0894DE8C, 4) == 0 && libc_memcmp((char *)p + 8, D_0894DE94, 4) == 0) {
        return 1;
    }
    return 0;
}
