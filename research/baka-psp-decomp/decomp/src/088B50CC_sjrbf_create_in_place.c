extern char D_0894C4FC[], D_0894C508[], D_0894C514[], D_0894C4D4[], sjrbf_type_id[], sjrbf_vtable[];
extern void sj_lock(void), sj_unlock(void), sj_report_error(char *);
extern void crw_strcpy_ignoring_capacity(char *, int, char *), crw_strcat_ignoring_capacity(char *, int, char *);
extern void memset(void *, int, int), sjrbf_reset_unlocked(void *), sjrbf_default_error_callback(void);

static inline void *error_text(char *c, char *m) {
    char b[64];
    crw_strcpy_ignoring_capacity(b, 64, c);
    crw_strcat_ignoring_capacity(b, 64, m);
    sj_report_error(b);
    return 0;
}

void *sjrbf_create_in_place(void *arg0, int n) {
    void *result;
    u32 *p;
    sj_lock();
    if (!arg0) {
        result = error_text(D_0894C4FC, D_0894C4D4);
    } else {
        result = 0;
        if (n < 76) {
            error_text(D_0894C508, D_0894C514);
        } else {
            void *raw = arg0;
            u32 aligned = (u32)arg0 + 3;
            aligned = __builtin_allegrex_ins(aligned, 0, 0, 2);
            p = (u32 *)aligned;
            memset(raw, 0, n);
            p[1] = 1;
            p[0] = (u32)sjrbf_vtable;
            p[2] = (u32)sjrbf_type_id;
            p[14] = (u32)sjrbf_default_error_callback;
            p[15] = (u32)p;
            p[16] = 0;
            p[17] = 0;
            result = p;
            sjrbf_reset_unlocked(p);
        }
    }
    sj_unlock();
    return result;
}
