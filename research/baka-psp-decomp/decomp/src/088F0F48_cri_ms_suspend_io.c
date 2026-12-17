extern void cri_ms_set_suspend_request(s32),cri_ms_close_files_if_allowed(void),cri_thread_delay_ms(s32);
extern s32 cri_ms_get_io_busy(void);
extern s32 cri_ms_suspend_requested;
void cri_ms_resume_io(void){cri_ms_set_suspend_request(0);}
void cri_ms_wait_for_idle(void){while(cri_ms_get_io_busy()==1)cri_thread_delay_ms(1);}
void cri_ms_suspend_io(void){cri_ms_set_suspend_request(1);cri_ms_wait_for_idle();cri_ms_close_files_if_allowed();}
s32 cri_ms_get_suspend_request(void){return cri_ms_suspend_requested;}