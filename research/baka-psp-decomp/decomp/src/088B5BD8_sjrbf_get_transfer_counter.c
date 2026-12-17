extern void sj_lock(void), sj_unlock(void), sj_report_error(char *);
extern void crw_strcpy_ignoring_capacity(char *, s32, char *), crw_strcat_ignoring_capacity(char *, s32, char *);
extern char D_0894C4B4[], D_0894C4D4[], D_0894C618[], D_0894C624[];

typedef struct {
    s32 vt;
    s32 valid;
    s32 pad[8];
    s32 values[1];
} Handle;

static inline s32 error_text(char *code, char *msg) {
    char buf[64];
    crw_strcpy_ignoring_capacity(buf, 64, code);
    crw_strcat_ignoring_capacity(buf, 64, msg);
    sj_report_error(buf);
    return 0;
}

s32 sjrbf_get_transfer_counter(Handle *p, u32 a, u32 b) {
    s32 result;
    sj_lock();
    if (!p) {
        result = error_text(D_0894C618, D_0894C4D4);
    } else if (!p->valid) {
        result = 0;
        error_text(D_0894C624, D_0894C4B4);
    } else {
        result = ((Handle *)((char *)p + (s32)((a * 2 + b) << 2)))->values[0];
    }
    sj_unlock();
    return result;
}
