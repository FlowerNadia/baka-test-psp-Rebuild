extern void cri_zero_memory(void*,u32);
extern void cri_cs_set_module_pointer(void),cri_report_error(s32,const char*),cri_report_error_code(s32,const char*,s32);
extern s32 sceKernelCreateLwMutex(void*,const char*,u32,s32,void*);
extern char D_089543C8[],D_089543D4[],D_0895440C[];

typedef union {
    unsigned long long whole;
    struct {
        u32 n;
        void *orig;
    } w;
} StatePair;

static inline StatePair make_state(u32 n, void *a) {
    StatePair s;
    s.w.n = n;
    s.w.orig = a;
    return s;
}

void *cri_cs_create_lwmutex(void *a, u32 n) {
    StatePair s = make_state(n, a);
    u32 *p = (u32 *)(((u32)a + 7) & ~7U);
    u32 size;
    void *orig;
    cri_cs_set_module_pointer();
    size = s.w.n;
    orig = s.w.orig;
    s.w.n = (size < 48);
    if (!s.w.n) {
        s.w.orig = p;
        cri_zero_memory(orig, size);
        p[1] = 0;
        p[0] = 0;
        if (sceKernelCreateLwMutex((char *)s.w.orig + 8, D_089543C8, 256, 0, 0) < 0) {
            cri_report_error(0, D_089543D4);
            goto fail;
        }
        goto done;
    } else {
        cri_report_error_code(0, D_0895440C, -3);
    }
fail:
    s.w.orig = 0;
done:
    return s.w.orig;
}
