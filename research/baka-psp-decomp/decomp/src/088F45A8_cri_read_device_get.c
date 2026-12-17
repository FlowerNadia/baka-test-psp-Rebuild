extern s32 cri_read_devices[2];
extern char D_08953E18[];
extern void cri_report_error_code(s32, char *, s32);

s32 cri_read_device_get(u32 idx) {
    if (idx >= 2) {
        cri_report_error_code(0, D_08953E18, -2);
        return 0;
    }
    return cri_read_devices[idx];
}