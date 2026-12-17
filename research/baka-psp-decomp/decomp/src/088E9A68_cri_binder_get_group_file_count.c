extern void cri_binder_get_node_by_id(s32, s32 *);
extern void *cri_binder_get_cpk_mount(s32);
extern s32 cpk_has_ready_gtoc(void *);
extern void cpk_mount_measure_group(void *, s32, s32, s32 *, s64 *);
extern void cri_cs_enter(s32);
extern void cri_cs_leave(s32);
extern void cri_report_error(s32, const char *);
extern void cri_report_error_code(s32, const char *, s32);

extern char D_0895239C[];
extern char D_089523A8[];
extern s32 cri_binder_critical_section;

s32 cri_binder_get_group_file_count(s32 a, s32 b, s32 c, s32 *out) {
    s32 id = 0;
    s32 n = 0;
    s64 value = 0;

    if (a == 0) {
        cri_report_error_code(0, D_0895239C, -2);
        return -2;
    }

    cri_cs_enter(cri_binder_critical_section);
    cri_binder_get_node_by_id(a, &id);
    if (id == 0) {
        cri_report_error(0, D_089523A8);
    } else {
        void *h = cri_binder_get_cpk_mount(id);
        if (cpk_has_ready_gtoc(h) != 0) {
            cpk_mount_measure_group(h, b, c, &n, &value);
        }
    }
    cri_cs_leave(cri_binder_critical_section);

    if (out != NULL) {
        *out = (n >= 0) ? n : 0;
    }
    return (id != 0) ? 0 : -1;
}
