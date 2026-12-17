extern volatile s32 D_08AE7BB0;
extern u64 sceKernelGetSystemTimeWide(void);
extern u64 __udivdi3(u64,u64);
extern void cri_timer_set_module_pointer(s32);
void cri_timer_release(void){D_08AE7BB0-=1;D_08AE7BB0;}
u64 cri_system_time_ms(void){return __udivdi3(sceKernelGetSystemTimeWide(),1000ULL);}
void cri_timer_acquire(void){s32 n;D_08AE7BB0+=1;n=D_08AE7BB0;if(n==1)cri_timer_set_module_pointer(n);}
s32 cri_thread_exchange_fcsr(s32 a){return 0;}