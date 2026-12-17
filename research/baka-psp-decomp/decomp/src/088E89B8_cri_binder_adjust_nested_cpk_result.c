#define W(p,n) (*(s32*)((u8*)(p)+(n)))
#define P(p,n) ((void*)W(p,n))
extern void cri_binder_has_checked_source_by_id(s32, void *);
extern void *cri_binder_lookup_bind_id(s32);

s32 cri_binder_adjust_nested_cpk_result(void *a, void *b) {
    void *t;
    void *p;
    s32 v[4];
    if (W(a, 28) != 2) return 1;
    t = P(a, 60);
    if (!(W(t, 476) & 2)) return 1;
    cri_binder_has_checked_source_by_id(W(t, 28), v);
    if (__builtin_expect(v[0] == 0, 1)) {
        W(b, 16) = 0;
        W(b, 36) = 0;
    }
    if (__builtin_expect(P(b, 0) != NULL, 1)) {
        p = cri_binder_lookup_bind_id(W(t, 28));
        if (__builtin_expect(p != NULL, 1)) {
            s32 x, y;
            p = P(p, 60);
            x = W(p, 0);
            y = W(p, 24);
            W(P(b, 0), 0) = x;
            W(P(b, 0), 24) = y;
        }
        return 0;
    }
    return 0;
}
