extern char D_0894A1F0[];
extern s32 adxt_force_center_pan;
extern s32 adx_enter_noop(void);
extern s32 adx_leave_noop(void);
extern void adx_report_error(const char *);
extern s32 adx_output_set_balance_noop(void *, s32);

void adxt_set_output_balance(void *p, s32 n) {
    adx_enter_noop();
    if (!p) {
        adx_report_error(D_0894A1F0);
    } else {
        if (n < -15) {
            *(s16 *)((u8 *)p + 0x46) = -15;
        } else if (n > 15) {
            *(s16 *)((u8 *)p + 0x46) = 15;
        } else {
            *(s16 *)((u8 *)p + 0x46) = n;
        }
        {
            void *out = *(void **)((u8 *)p + 12);
            if (!adxt_force_center_pan) {
                adx_output_set_balance_noop(out, *(s16 *)((u8 *)p + 0x46));
            } else {
                adx_output_set_balance_noop(out, 0);
            }
        }
    }
    adx_leave_noop();
}