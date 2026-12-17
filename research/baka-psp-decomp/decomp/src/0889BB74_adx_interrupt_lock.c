extern s32 adx_service_thread_refcount;
extern volatile s32 adx_log_mode;
s32 adx_service_threads_initialized(void){return adx_service_thread_refcount!=0;}
void adx_set_log_mode(s32 a){adx_log_mode=a;}
extern s32 adx_interrupt_lock_depth;
extern s32 adx_saved_interrupt_state;
extern s32 sceKernelCpuSuspendIntr(void);
extern void sceKernelCpuResumeIntr(s32);
void adx_interrupt_lock(void){if(!adx_interrupt_lock_depth)adx_saved_interrupt_state=sceKernelCpuSuspendIntr();adx_interrupt_lock_depth++;}
void adx_interrupt_unlock(void){if(--adx_interrupt_lock_depth==0)sceKernelCpuResumeIntr(adx_saved_interrupt_state);{s32 n=adx_interrupt_lock_depth;if(n<0)n=0;adx_interrupt_lock_depth=n;}}