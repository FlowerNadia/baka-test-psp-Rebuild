extern s64 crifs_get_path_size64(char *);
extern void cri_report_error_code(void *, char *, s32);
extern char D_089515B8[];

s32 crifs_get_path_size_capped(char *p) {
    s32 r;
    if (!p) {
        cri_report_error_code(p, D_089515B8, -2);
        return 0;
    }
    r = (s32)crifs_get_path_size64(p);
    return r < 0 ? 0x7FFFF800 : r;
}
