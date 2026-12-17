extern volatile s32 cri_ms_notify_count, cri_ms_notify_arg, D_08AE7504, cri_ms_change_latch;

s32 cri_ms_callback(s32 a, s32 b, s32 c) {
    D_08AE7504 = c;
    cri_ms_notify_count = a;
    cri_ms_notify_arg = b;
    if (b != 1) {
        cri_ms_change_latch = 1;
    } else if (a >= 2) {
        cri_ms_change_latch = b;
    }
    return 0;
}
