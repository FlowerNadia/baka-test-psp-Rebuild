typedef struct BinderW { s32 f[16]; } BinderW;
extern BinderW D_08AE7060;
extern s32 D_08AE70A0[4];
extern volatile BinderW *volatile D_08AE6E0C;
extern s32 cri_binder_id_capacity, cri_binder_node_path_capacity;
extern s32 D_08AE6E18, D_08AE6E1C, D_08AE6E20, D_08AE6E24, D_08AE6E28, cri_binder_binding_count;
extern char D_08951C20[], D_08951C60[], D_08951C94[];
extern void *memset(void *, s32, u32);
extern void cri_binder_reset_node_fields(void *);
extern s32 cri_binder_init_node_pool(void *, s32, s32);
extern s32 cri_binder_calc_pool_work_size(s32, s32);
extern void cri_binder_destroy_mutexes(void);
extern s32 cri_binder_create_mutexes(void);
extern s32 cri_binder_configure_allocator(s32, s32, s32);
extern void *binder_init_work_entries(u32, s32);
extern void cri_report_error(s32, const char *);

s32 binder_initialize(s32 a, s32 b, s32 work, s32 size) {
    u32 aligned;
    s32 r = 0;
    s32 result;

    if (D_08AE6E0C) {
        cri_report_error(1, D_08951C94);
        result = cri_binder_id_capacity;
    } else if (a < 0) {
        cri_report_error(0, D_08951C20);
        result = 0;
    } else if (cri_binder_create_mutexes() != 0) {
        result = 0;
    } else {
        if (!a) {
            result = 0;
            goto done;
        }
        if (size < cri_binder_calc_pool_work_size(a, b)) {
            cri_report_error(0, D_08951C60);
            cri_binder_destroy_mutexes();
            result = 0;
        } else {
            s32 *q;
            aligned = (u32)binder_init_work_entries(work, a);
            memset(&D_08AE7060, 0, 64);
            q = D_08AE70A0;
            D_08AE7060.f[0] = 0;
            q[1] = 0;
            aligned += 31;
            aligned = (aligned & ~31u);
            q[2] = 0;
            q[3] = 0;
            D_08AE70A0[0] = 0;
            D_08AE7060.f[2] = 0;
            D_08AE7060.f[1] = aligned;
            D_08AE7060.f[9] = 0;
            cri_binder_reset_node_fields(&D_08AE7060);
            q[3] = aligned;
            D_08AE7060.f[6] = 1;
            D_08AE7060.f[7] = 6;
            D_08AE7060.f[8] = 2;
            D_08AE70A0[0] = 0;
            q[1] = work;
            q[2] = size;
            D_08AE6E18 = 0;
            D_08AE6E1C = 0;
            D_08AE6E20 = 0;
            D_08AE6E24 = 0;
            D_08AE6E28 = 0;
            cri_binder_binding_count = 0;
            D_08AE7060.f[15] = (s32)q;
            if (a > 0) {
                r = cri_binder_init_node_pool(&D_08AE7060, a, b);
            }
            D_08AE6E0C = &D_08AE7060;
            cri_binder_node_path_capacity = b;
            cri_binder_id_capacity = r;
            cri_binder_configure_allocator(0, 0, 0);
            result = cri_binder_id_capacity;
        }
    }
done:
    return result;
}
