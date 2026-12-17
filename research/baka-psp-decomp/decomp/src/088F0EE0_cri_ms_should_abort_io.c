extern s32 cri_io_has_power_event(void),cri_ms_has_latched_change(void),cri_ms_get_suspend_request(void);
s32 cri_ms_should_abort_io(void){s32 r;if(cri_io_has_power_event()==1)r=1;else if(cri_ms_has_latched_change()==1)r=1;else r=cri_ms_get_suspend_request()==1;return r;}
extern s32 cri_ms_io_busy,cri_ms_file_slots[];
extern s32 cri_io_get_device_resolver(void);
extern void cri_ms_close_tracked_files(void);
void cri_ms_set_io_busy(s32 a){cri_ms_io_busy=a;}
s32 cri_ms_get_file_slot(u32 a){s32 r=0;if(a<11)r=cri_ms_file_slots[a];return r;}
void cri_ms_close_files_if_allowed(void){if(!cri_io_get_device_resolver())cri_ms_close_tracked_files();}