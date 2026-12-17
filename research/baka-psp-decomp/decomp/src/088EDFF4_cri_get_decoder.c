extern s32 cri_decode_device_count_value,cri_decode_devices,cri_decode_workspaces[];
extern s32 cri_job_device_service(s32),cri_job_list_pop_highest_priority(s32);
s32 cri_decode_device_count(void){return cri_decode_device_count_value;}
s32 cri_get_decoder(s32 a){return cri_decode_workspaces[a];}
void cri_decode_device_service(void){cri_job_device_service(cri_decode_devices);}
s32 cri_job_queue_pop_unlocked(s32 *a){s32 t=a[22];if(t)a[22]=0;else t=cri_job_list_pop_highest_priority(a[21]);return t;}