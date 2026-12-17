s32 cpk_fold_path_char(s32 a) {
    u64 cc = (u32)(s32)(s8)a;
    s32 r;
    if ((((u32)cc - 'a') & 0xFFU) < 26U) {
        r = (s8)((s32)(u32)cc - 0x20);
    } else {
        r = ((s32)(u32)cc == '\\') ? '/' : (s32)(u32)cc;
    }
    return r;
}
