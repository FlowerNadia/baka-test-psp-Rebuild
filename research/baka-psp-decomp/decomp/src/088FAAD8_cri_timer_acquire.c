extern volatile s32 D_08AE7BB0;extern void cri_timer_set_module_pointer(void);
void cri_timer_acquire(void){D_08AE7BB0++;if(D_08AE7BB0==1)cri_timer_set_module_pointer();}