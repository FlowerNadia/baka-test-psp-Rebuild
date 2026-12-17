s32 adx_output_status_zero_stub(void) {return 0;}
extern void psprna_get_sample_counter_and_rate(s32,s32); extern s32 psprna_get_sample_rate(s32);
void adx_output_get_sample_counter_and_rate(s32 a,s32 b,s32 *c){psprna_get_sample_counter_and_rate(a,b);*c=psprna_get_sample_rate(a);}
extern s32 adx_group2_exit_request,adx_group2_iteration_count;
extern void sceKernelExitThread(s32); extern void sceDisplayWaitVblankStart(void); extern void svm_exec_server_group_2(void);
s32 adx_group2_thread(void){adx_group2_iteration_count=0;while(!adx_group2_exit_request){sceDisplayWaitVblankStart();svm_exec_server_group_2();adx_group2_iteration_count++;}adx_group2_exit_request=0;sceKernelExitThread(0);return 0;}
typedef struct {s32 a,b,c,d,e,f;} Copy24;
extern Copy24 adx_output_config;
void adx_get_output_config(Copy24 *p){p->a=adx_output_config.a;p->b=adx_output_config.b;p->c=adx_output_config.c;p->d=adx_output_config.d;p->e=adx_output_config.e;p->f=adx_output_config.f;}