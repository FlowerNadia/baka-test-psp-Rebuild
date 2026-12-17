extern char D_089537F0[];
extern void cri_report_error_code(s32, char *, s32);
extern s32 cri_loader_start_read(s32, s64, s32, s32, s32);

s32 cri_loader_read_range_i32(s32 a, s32 b, s32 c, s32 d, s32 e) {
    switch (a == 0) {
        case 1:
            cri_report_error_code(0, D_089537F0, -2);
            return -2;
        default:
            return cri_loader_start_read(a, (s64)b, c, d, e);
    }
}