extern void adx_enter_noop(void);
extern void adx_leave_noop(void);
extern void adxt_GetTime(void *, s32 *, s32 *);

s32 adxt_get_centiseconds(void *arg0) {
    s32 pair[2];
    s32 r;

    adx_enter_noop();
    adxt_GetTime(arg0, &pair[0], &pair[1]);
    r = (s32)(((f32)pair[0] / (f32)pair[1]) * 100.0f);
    adx_leave_noop();
    return r;
}