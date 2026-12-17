typedef struct {
    s32 enabled;
    char *a;
    char *b;
    char bufA[256];
    char bufB[256];
} Paths;

extern Paths D_08AE6E40;
extern char D_08952398[];
extern s32 cri_binder_bind_unbind_lock;
extern void cri_cs_enter(s32);
extern void cri_cs_leave(s32);
extern s32 cri_snprintf(char *, s32, const char *, ...);

s32 cri_binder_set_group_selection(const char *a, const char *b) {
    cri_cs_enter(cri_binder_bind_unbind_lock);
    if (a == NULL) {
        D_08AE6E40.bufA[0] = 0;
        D_08AE6E40.a = NULL;
    } else {
        cri_snprintf(D_08AE6E40.bufA, 256, D_08952398, a);
        D_08AE6E40.a = D_08AE6E40.bufA;
    }
    if (b == NULL) {
        D_08AE6E40.bufB[0] = 0;
        D_08AE6E40.b = NULL;
    } else {
        cri_snprintf(D_08AE6E40.bufB, 256, D_08952398, b);
        D_08AE6E40.b = D_08AE6E40.bufB;
    }
    if (a == NULL) {
        D_08AE6E40.enabled = 0;
    } else {
        D_08AE6E40.enabled = 1;
    }
    cri_cs_leave(cri_binder_bind_unbind_lock);
    return 0;
}
