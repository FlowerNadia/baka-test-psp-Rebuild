typedef union {
    s32 w[8];
    struct {
        s32 a, b, c, d;
        u64 off;
        s32 e, f;
    } s;
} __attribute__((may_alias)) Record;
typedef struct {
    Record r;
    s32 g, h;
} Lookup;
extern void *cri_binder_get_cpk_mount(void *);
extern s32 cpk_lookup_path_info(void *, Lookup *, const char *);
extern s32 cpk_lookup_id_info(void *, Lookup *, s32);

s32 cri_binder_lookup_cpk_entry_info(void *obj, const char *name, u16 id, Record *out) {
    void *p = cri_binder_get_cpk_mount(obj);
    s32 n;
    if (!p) {
        return -1;
    }
    Lookup v = {0};
    if (!name) {
        n = cpk_lookup_id_info(p, &v, id);
    } else {
        n = cpk_lookup_path_info(p, &v, name);
    }
    if (n != 1) {
        return -1;
    }
    if (out) {
        s32 a = v.r.w[0];
        s32 b = v.r.w[1];
        s32 c = v.r.w[2];
        s32 d = v.r.w[3];
        u64 off = v.r.s.off;
        s32 e = v.r.w[6];
        s32 f = v.r.w[7];
        out->w[0] = a;
        out->w[1] = b;
        out->w[2] = c;
        out->w[3] = d;
        out->s.off = off;
        out->w[6] = e;
        out->w[7] = f;
    }
    return 0;
}