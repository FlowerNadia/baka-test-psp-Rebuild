typedef struct {
    u8 pad0[0x1C];
    vs32 state;
    u8 pad1[0x1C];
    u8 *sub;
} Binder;
void *cri_binder_lookup_bind_id(s32);
s32 cpk_has_ready_itoc(void *);
s32 cpk_mount_estimate_itoc_cache_entries(void *, s32);
void cri_report_error(s32, char *);
void cri_report_error_code(s32, char *, s32);
extern char D_08952694[], D_089526A0[], D_089526BC[];

s32 cri_binder_get_itoc_cache_work_size(s32 a, s32 n, s32 *out) {
    Binder *p = cri_binder_lookup_bind_id(a);
    u8 *b;
    if (((p == 0) | (out == 0)) || n <= 0) {
        cri_report_error_code(0, D_08952694, -2);
        return -2;
    }
    if ((p->state != 2) | (p->sub == 0)) {
        cri_report_error(0, D_089526A0);
        return -1;
    }
    b = p->sub + 32;
    if (cpk_has_ready_itoc(b) != 1) {
        cri_report_error(1, D_089526BC);
        *out = 0;
        return 0;
    }
    *out = cpk_mount_estimate_itoc_cache_entries(b, n) * 8 + 32;
    return 0;
}
