typedef struct Dev2 {
    s32 v[11];
    s32 lock;
} Dev2;
extern Dev2 *cri_binder_lookup_bind_id(s32);
extern void cri_binder_service_node(s32, Dev2 *);

s32 cri_binder_get_bind_status(s32 a, s32 *out) {
    Dev2 *p = cri_binder_lookup_bind_id(a);
    if (p == NULL) {
        if (out != NULL) {
            *out = (a == 0) ? 6 : 4;
        }
        return -2;
    }
    cri_binder_service_node(a, p);
    if (out == NULL) {
        return -2;
    }
    p = cri_binder_lookup_bind_id(a);
    if (p == NULL) {
        *out = 4;
    } else {
        *out = p->v[8];
    }
    return 0;
}
