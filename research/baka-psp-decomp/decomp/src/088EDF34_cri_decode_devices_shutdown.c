extern s32 cri_decode_device_count_value;
extern void *cri_decode_devices[1], *cri_decode_workspaces[1];
extern u8 cri_decode_device_storage[], cri_decode_workspace_storage[];
extern void cri_job_device_destroy(void *);
extern void crilayla_destroy_noop(void *);
extern void *memset(void *, s32, u32);

s32 cri_decode_devices_shutdown(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if (cri_decode_workspaces[i]) {
            crilayla_destroy_noop(cri_decode_workspaces[i]);
            cri_decode_workspaces[i] = 0;
        }
        if (cri_decode_devices[i]) {
            cri_job_device_destroy(cri_decode_devices[i]);
            cri_decode_devices[i] = 0;
        }
    }
    memset(cri_decode_workspace_storage, 0, 0x124);
    memset(cri_decode_device_storage, 0, 0xD8);
    cri_decode_device_count_value = 0;
    return 0;
}
