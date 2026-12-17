s32 cri_binder_path_equals(u8 *a, u8 *b) {
    s32 lead = 0;
    u8 *p = a;
    while (*p && *b) {
        u8 first = *p;
        u32 c = *b;
        p++;
        b++;
        if (lead) {
            lead = 0;
        } else if ((s8)first < 0) {
            lead = 1;
        } else {
            c = (c ^ 0x5c) ? c : 0x2f;
        }
        if (__builtin_expect(first != c, 1)) {
            return 0;
        }
    }
    if (!*p) {
        if (!*b) {
            return 1;
        }
    }
    return 0;
}
