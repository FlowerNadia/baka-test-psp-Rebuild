extern char D_08953FE8[], D_0895403C[];
extern char *cpk_utf_get_string_by_name(s32, s32, char *);
extern s32 cpk_compare_path_with_entry(char *, char *, char *);
extern s32 cpk_toc_row_count(s32 *);
extern void cpk_toc_read_entry(s32 *, char **, s32);

s32 cpk_toc_find_path_linear(s32 *a, char **out, char *key) {
    s32 n, i;
    char *f, *d;
    n = cpk_toc_row_count(a);
    for (i = 0; i < n; i++) {
        f = cpk_utf_get_string_by_name(*a, i, D_0895403C);
        d = cpk_utf_get_string_by_name(*a, i, D_08953FE8);
        if (cpk_compare_path_with_entry(key, d, f) == 0) {
            out[1] = f;
            out[0] = d;
            cpk_toc_read_entry(a, out, i);
            return 1;
        }
    }
    return 0;
}