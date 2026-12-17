extern s32 adx_service_thread_refcount,adx_service_priorities[12],adx_group2_exit_request,adx_group4_exit_request,D_08ADA7C0,adx_service_caller_priority,adx_group4_thread_priority;
extern volatile s32 D_08ADA7A4,adx_group2_thread_id,adx_group4_thread_id,adx_service_caller_thread_id;
extern volatile s32 D_0895CEF4;
static void log_version(s32 a,s32 b,s32 c){}
extern char D_08949E04[],D_08949E14[],D_08949E24[];
void svm_init(void);void adx_interrupt_lock(void),adx_interrupt_unlock(void),adx_group2_thread(void),adx_group4_thread(void);
void svm_set_lock_callback(void (*)(void),s32),svm_set_unlock_callback(void (*)(void),s32);
s32 sceKernelGetThreadId(void),sceKernelGetThreadCurrentPriority(void);
s32 sceKernelCreateThread(char*,void (*)(void),s32,s32,s32,s32);
s32 sceKernelStartThread(s32,s32,s32),sceKernelChangeThreadPriority(s32,s32);
void libc_puts(char*);
void adx_init_service_threads(s32 *p){
s32 priority; s32 count=adx_service_thread_refcount;
log_version(0,0,D_0895CEF4);D_08ADA7A4=0;
if(!count){
svm_init();svm_set_lock_callback(adx_interrupt_lock,0);svm_set_unlock_callback(adx_interrupt_unlock,0);
if(!p){adx_service_priorities[5]=32;adx_service_priorities[0]=16;adx_service_priorities[1]=17;adx_service_priorities[3]=22;adx_service_priorities[4]=24;adx_service_priorities[6]=50;}
else{adx_service_priorities[5]=p[4];adx_service_priorities[0]=p[0];adx_service_priorities[1]=p[1];adx_service_priorities[3]=p[2];adx_service_priorities[4]=p[3];adx_service_priorities[6]=p[5];}
adx_service_caller_thread_id=sceKernelGetThreadId();
adx_service_caller_priority=sceKernelGetThreadCurrentPriority();
adx_group2_exit_request=0;adx_group4_exit_request=0;D_08ADA7C0=0;
priority=adx_service_priorities[4];
adx_group2_thread_id=sceKernelCreateThread(D_08949E04,adx_group2_thread,adx_service_priorities[3],0x8000,0,0);
if(sceKernelStartThread(adx_group2_thread_id,0,0))libc_puts(D_08949E14);
adx_group4_thread_id=sceKernelCreateThread(D_08949E24,adx_group4_thread,priority,0x4000,0,0);
if(sceKernelStartThread(adx_group4_thread_id,0,0))libc_puts(D_08949E14);
adx_group4_thread_priority=priority;sceKernelChangeThreadPriority(adx_service_caller_thread_id,adx_service_priorities[5]);
}
adx_service_thread_refcount++;
}