typedef struct { s32 a, b, c; } S1154;
extern char D_089535C8[];
extern void cri_report_error_code(s32, char *, s32);
extern s32 handle_manager_work_size(s32, s32);

s32 cri_loader_calculate_work_size(S1154 t, s32 *out) {
    s32 size, a, b;

    if (t.a < 0 || t.b < 0 || t.c < 0 || !out) {
        cri_report_error_code(0, D_089535C8, -2);
        return -2;
    }
    size = ((t.c + 7) / 8) * 8 + 0x128;
    if (t.a) {
        a = handle_manager_work_size(size, t.a);
    } else {
        a = 0;
    }
    if (t.b) {
        b = handle_manager_work_size(size, t.b);
    } else {
        b = 0;
    }
    *out = a + b;
    return 0;
}