extern char D_08953EC0[];
extern char D_08953ECC[];
extern s32 cri_writer_initialized;

extern void cri_report_error_code(s32, char *, s32);
extern void cri_report_error(s32, char *);
extern void cri_fs_init_noop(void);
extern void cri_writer_shutdown(void);
extern s32 cri_writer_create_pool(s32, s32, void *, s32);

s32 cri_writer_init(s32 a, s32 b, void *p, s32 d) {
    s32 r;

    if (a < 0 || b < 0 || !p) {
        cri_report_error_code(0, D_08953EC0, -2);
        return -2;
    }
    if (cri_writer_initialized) {
        cri_report_error(0, D_08953ECC);
        return -1;
    }
    cri_writer_initialized = 1;
    cri_fs_init_noop();
    r = cri_writer_create_pool(a, b, p, d);
    if (r) {
        cri_writer_shutdown();
        return r;
    }
    return 0;
}
