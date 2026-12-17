extern s32 cri_binder_get_cpk_mount(void *);
extern s32 cpk_lookup_row_info(s32, void *, s32);
extern s32 cpk_lookup_path_info(s32, void *, s32);
extern s32 cpk_lookup_id_info(s32, void *, u16);
extern void cri_cs_enter(s32);
extern void cri_cs_leave(s32);
extern void cri_report_error(s32, const char *);
extern void cri_report_error_code(s32, const char *, s32);
extern char D_08952424[], D_08952448[], D_08952480[];
extern s32 cri_binder_critical_section;

typedef struct {
    s32 kind;
    union {
        s32 value;
        u16 id;
    } u;
} Query9E;

s32 cri_binder_query_cpk_entry_crc(void *arg0, Query9E *arg1, s32 *arg2) {
    s32 info[10];
    s32 status = 0;
    s32 ctx;

    if (arg0 == NULL) {
        cri_report_error_code(0, D_08952480, -2);
        return -2;
    }
    ctx = cri_binder_get_cpk_mount(arg0);
    if (ctx == 0) {
        cri_report_error(0, D_08952424);
        return -1;
    }
    info[0] = 0;
    info[1] = 0;
    info[2] = 0;
    info[3] = 0;
    info[4] = 0;
    info[5] = 0;
    info[6] = 0;
    info[7] = 0;
    info[8] = 0;
    info[9] = 0;
    cri_cs_enter(cri_binder_critical_section);
    if (arg1->kind == 1) {
        status = cpk_lookup_id_info(ctx, info, arg1->u.id);
    } else if (arg1->kind == 0) {
        status = cpk_lookup_row_info(ctx, info, arg1->u.value);
    } else if (arg1->kind == 2) {
        status = cpk_lookup_path_info(ctx, info, arg1->u.value);
    }
    cri_cs_leave(cri_binder_critical_section);
    if (status != 1) {
        cri_report_error(0, D_08952448);
        return -1;
    }
    if (arg2 != NULL) {
        *arg2 = info[8];
    }
    return 0;
}
