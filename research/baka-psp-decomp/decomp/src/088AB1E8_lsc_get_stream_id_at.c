extern void lsc_entry_hook_noop(void), lsc_exit_hook_noop(void), lsc_report_error(const char *, ...);
extern char D_0894B5B0[], D_0894B5DC[];

static inline u8 *offset(void *p, s32 n) {
    return (u8 *)p + n;
}

s32 lsc_get_stream_id_at(void *p, s32 no) {
    s32 r;
    lsc_entry_hook_noop();
    if (!p) {
        lsc_report_error(D_0894B5B0);
        r = -1;
    } else if (no < 0 || no >= *(s32 *)((u8 *)p + 0x24)) {
        lsc_report_error(D_0894B5DC, no);
        r = -1;
    } else {
        s32 x = *(s32 *)((u8 *)p + 0x20) + no;
        s32 q = x + ((u32)(x >> 31) >> 28);
        q = __builtin_allegrex_ins(q, 0, 0, 4);
        r = *(s32 *)(offset(p, (x - q) * 32) + 0x38);
    }
    lsc_exit_hook_noop();
    return r;
}
