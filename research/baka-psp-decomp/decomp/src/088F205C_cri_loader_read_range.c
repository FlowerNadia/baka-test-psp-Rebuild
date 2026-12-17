extern char D_089537E4[];
extern void cri_report_error_code(s32, const char *, s32);
extern s32 cri_loader_submit_range(s32 a, s64 offset, s64 size, s32 buf, s64 size2);

s32 cri_loader_read_range(s32 a, s64 offset, s64 size, s32 buf, s64 size2) {
    switch (a != 0) {
        default:
            return cri_loader_submit_range(a, offset, size, buf, size2);
        case 0:
            cri_report_error_code(0, D_089537E4, -2);
            return -2;
    }
}
