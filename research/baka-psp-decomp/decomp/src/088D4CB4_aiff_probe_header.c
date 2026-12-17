/* identical to wave_has_riff_header (matched), with its names changed by decompdecomp */
extern char D_0894FD5C[], D_0894FD64[];
extern s32 libc_memcmp(void *, void *, s32);

s32 aiff_probe_header(void *p) {
    if (libc_memcmp(p, D_0894FD5C, 4) == 0 && libc_memcmp((char *)p + 8, D_0894FD64, 4) == 0) {
        return 1;
    }
    return 0;
}
