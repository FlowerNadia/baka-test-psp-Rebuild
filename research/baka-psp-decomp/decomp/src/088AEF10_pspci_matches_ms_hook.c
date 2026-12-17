extern s32 libc_cstring_length(const char *);
extern s32 pspci_ms_open_hook;
extern s8 D_0894BDB4[];

static inline s32 split_mask(s32 t) {
    if (t < 0) {
        s32 a = t | 256;
        return a & 255;
    } else {
        s32 b = t ^ 256;
        return b & 255;
    }
}
static inline s8 compare_char(s32 a, s32 b) {
    s32 t = a - 97;
    if ((u32)split_mask(t) < 26U) return b - a + 32;
    return b - a;
}

s32 pspci_matches_ms_hook(const s8 *name, s32 mode) {
    const s8 *suffix = D_0894BDB4;
    s32 length = libc_cstring_length((const char *)name);
    s32 result = 0;
    s32 i;
    if (pspci_ms_open_hook) {
        if (mode == 3) {
            if (length >= 5) {
                const s8 *p = name + length - 5;
                for (i = 0; i < 5; i++, p++, suffix++) {
                    s8 c = *p;
                    c = compare_char(c, *suffix);
                    if (c) {
                        result = 0;
                        goto done;
                    }
                }
                result = 1;
            }
        }
    }
done:
    return result;
}
