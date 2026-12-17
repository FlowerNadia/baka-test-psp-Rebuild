extern char D_08953FE8[], D_0895403C[];
extern char *cpk_utf_get_string_by_name(s32, s32, char *);
extern s32 cpk_compare_path_with_entry(char *, char *, char *);
extern s32 cpk_toc_row_count(s32 *);
extern void cpk_toc_read_entry(s32 *, char **, s32);

s32 cpk_toc_find_path_binary(s32 *a, char **volatile out, char *key) {
    s32 lo = 0;
    s32 hi = cpk_toc_row_count(a) - 1;
    while (1) {
        s32 v = lo + hi;
        s32 mid;
        char *f;
        char *d;
        s32 r;
        v += (u32)v >> 31;
        mid = __builtin_allegrex_ext(v, 1, 16);
        f = cpk_utf_get_string_by_name(*a, mid, D_0895403C);
        d = cpk_utf_get_string_by_name(*a, mid, D_08953FE8);
        r = cpk_compare_path_with_entry(key, d, f);
        if (r == 0) {
            char *volatile *o = out;
            char **o2;
            o[1] = f;
            o2 = out;
            o[0] = d;
            cpk_toc_read_entry(a, o2, mid);
            return 1;
        }
        if (lo >= hi) {
            break;
        }
        if (__builtin_expect(r >= 0, 1)) {
            lo = (u16)(mid + 1);
        } else {
            if (mid != 0) {
                if (mid == lo) {
                    break;
                }
                mid = (u16)(mid - 1);
            }
            hi = mid;
        }
    }
    return 0;
}
