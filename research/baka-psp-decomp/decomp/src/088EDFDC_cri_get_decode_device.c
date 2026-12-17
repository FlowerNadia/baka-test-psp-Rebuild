extern s32 cri_decode_device_count_value,cri_decode_devices[],cri_decode_workspaces;
extern u8 cri_decode_device_storage[],cri_decode_workspace_storage[];
extern void cpk_itoc_build_offset_cache(void*),cri_job_device_destroy(s32),crilayla_destroy_noop(s32);
extern void *memset(void*,s32,u32);
void cpk_mount_build_itoc_offset_cache(u8*a){cpk_itoc_build_offset_cache(a+0x10c);}
s32 cri_decode_devices_shutdown(void){if(cri_decode_workspaces){crilayla_destroy_noop(cri_decode_workspaces);cri_decode_workspaces=0;}s32 i;for(i=0;i<1;i++){if(cri_decode_devices[i]){cri_job_device_destroy(cri_decode_devices[i]);cri_decode_devices[i]=0;}}memset(cri_decode_workspace_storage,0,0x124);memset(cri_decode_device_storage,0,0xd8);cri_decode_device_count_value=0;return 0;}
s32 cri_decode_device_count(void){return cri_decode_device_count_value;}
s32 cri_get_decode_device(s32 a){return cri_decode_devices[a];}