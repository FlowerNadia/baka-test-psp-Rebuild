extern char D_08953EFC[];
extern void * volatile cri_writer_pool;
extern s32 cri_writer_extra_bytes;
extern s32 cri_writer_calc_work_size(void *, s32, s32 *);
extern void cri_report_error_code(s32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void *handle_manager_create(s32, void *, void *, s32);
s32 cri_writer_create_pool(void *a, s32 b, void *c, s32 d) {
    s32 info[4];
    s32 v;
    if (cri_writer_calc_work_size(a, b, info) != 0 || d < info[0]) {
        cri_report_error_code(0, D_08953EFC, -3);
        return -1;
    }
    if (!d) return 0;
    memset(c, 0, d);
    v = b + 7;
    v += (u32)(v >> 31) >> 29;
    v = __builtin_allegrex_ins(v, 0, 0, 3);
    cri_writer_pool = handle_manager_create(v + 0xC0, a, c, d);
    if (!cri_writer_pool) return -1;
    cri_writer_extra_bytes = b;
    return 0;
}
