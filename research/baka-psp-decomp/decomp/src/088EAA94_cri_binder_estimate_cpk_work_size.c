extern char D_08952568[];
extern void cri_report_error_code(s32, char *, s32);
extern s32 cri_fs_get_mount_config(u32, s32 *);
extern s32 cpk_mount_estimate_work_size(void *, s32);

s32 cri_binder_estimate_cpk_work_size(s32 a, s32 b, s32 c, s32 *d) {
    struct { s32 b, a, c; } in;
    s32 out[8];
    if (!d) {
        cri_report_error_code(0, D_08952568, -2);
        return -2;
    }
    in.a = a;
    in.b = b;
    in.c = c;
    cri_fs_get_mount_config(0, out);
    *d = cpk_mount_estimate_work_size(&in, out[6]) + 0x328;
    return 0;
}
