extern void *cri_read_devices[2];extern s32 cri_read_devices_init_flag;extern char cri_read_device_work[];
extern void cri_job_device_destroy(void *);
extern void *memset(void *,s32,s32);
s32 cri_read_devices_shutdown(void){if(cri_read_devices[0]){cri_job_device_destroy(cri_read_devices[0]);cri_read_devices[0]=0;}if(cri_read_devices[1]){cri_job_device_destroy(cri_read_devices[1]);cri_read_devices[1]=0;}memset(cri_read_device_work,0,0x1B0);cri_read_devices_init_flag=0;return 0;}