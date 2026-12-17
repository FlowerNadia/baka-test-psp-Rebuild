typedef struct {
    u8 pad[0xAC];
    s32 lock;
} Loader;

extern char D_08953B74[];
extern char D_08953B80[];
extern void cri_report_error_code(s32, char *, s32);
extern s32 cri_atomic_exchange_s32(s32 *, s32);
extern s32 cri_loader_cancel_internal(Loader *);

s32 cri_loader_cancel(Loader *a) {
    s32 r;
    switch (a == 0) {
        case 1:
            cri_report_error_code(0, D_08953B74, -2);
            return -2;
        default:
            if (cri_atomic_exchange_s32(&a->lock, 1) != 1) {
                r = cri_loader_cancel_internal(a);
                cri_atomic_exchange_s32(&a->lock, 0);
            } else {
                cri_report_error_code(0, D_08953B80, -4);
                return -4;
            }
            return r;
    }
}
