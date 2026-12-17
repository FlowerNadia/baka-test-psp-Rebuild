extern volatile s32 adx_log_mode;
void adx_set_log_mode(s32 a){adx_log_mode=a;}
extern s32 adx_service_priorities[12],adx_service_thread_refcount;
void adx_get_service_priorities(s32 *p){p[4]=adx_service_priorities[5];p[0]=adx_service_priorities[0];p[1]=adx_service_priorities[1];p[2]=adx_service_priorities[3];p[3]=adx_service_priorities[4];p[5]=adx_service_priorities[6];}
s32 adx_service_threads_initialized(void){return adx_service_thread_refcount!=0;}
extern u32 adx_group2_exit_request; extern volatile u32 adx_group2_iteration_count;
extern void sceKernelExitThread(s32),sceDisplayWaitVblankStart(void),svm_exec_server_group_2(void);
s32 adx_group2_thread(void){adx_group2_iteration_count=0;while(!adx_group2_exit_request){sceDisplayWaitVblankStart();svm_exec_server_group_2();adx_group2_iteration_count++;}adx_group2_exit_request=0;sceKernelExitThread(0);return 0;}