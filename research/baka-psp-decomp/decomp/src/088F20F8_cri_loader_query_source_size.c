typedef struct {
    u8 pad[0xAC];
    s32 lock;
} Loader;

extern char D_089537FC[];
extern char D_08953808[];
extern void cri_report_error_code(s32, char *, s32);
extern s32 cri_atomic_exchange_s32(s32 *, s32);
extern s32 cri_loader_get_source_size(Loader *, s64 *);

s32 cri_loader_query_source_size(Loader *a, s64 *b) {
    s32 r;
    if (a == 0 || b == 0) {
        cri_report_error_code(0, D_089537FC, -2);
        return -2;
    }
    if (cri_atomic_exchange_s32(&a->lock, 1) != 1) {
        r = cri_loader_get_source_size(a, b);
        cri_atomic_exchange_s32(&a->lock, 0);
    } else {
        cri_report_error_code(0, D_08953808, -4);
        return -4;
    }
    return r;
}