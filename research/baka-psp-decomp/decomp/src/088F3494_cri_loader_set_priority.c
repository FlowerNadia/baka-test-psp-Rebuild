typedef struct {
    u8 p0[0x18];
    volatile s32 value;
    u8 p1[0x8C];
    volatile s32 current;
} ObjF;
extern char D_08953BEC[];
extern void cri_report_error_code(s32, const char *, s32);

s32 cri_loader_set_priority(ObjF *p, s32 n) {
    s32 r;
    switch (p == 0) {
        case 1:
            cri_report_error_code(0, D_08953BEC, -2);
            r = -2;
            break;
        default:
            p->value = n;
            p->current = n;
            r = 0;
            break;
    }
    return r;
}
