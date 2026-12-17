extern char D_08953EB4[];
extern void cri_report_error_code(s32, char *, s32);
extern void *handle_manager_work_size(s32, s32);

s32 cri_writer_calc_work_size(s32 a, s32 n, void **out) {
    s32 size;
    if ((n | a) < 0) {
        cri_report_error_code(0, D_08953EB4, -2);
        return -2;
    }
    if (out) {
        n += 7;
        size = __builtin_allegrex_ins(n + ((u32)(n >> 31) >> 29), 0, 0, 3) + 0xC0;
        if (a) {
            *out = handle_manager_work_size(size, a);
        } else {
            *out = 0;
        }
    }
    return 0;
}