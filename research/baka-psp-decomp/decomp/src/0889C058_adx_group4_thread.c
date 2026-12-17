/* identical to adx_group2_thread (matched), with its names changed by decompdecomp */
extern s32 adx_group4_exit_request; extern volatile s32 adx_group4_iteration_count;
extern void sceKernelExitThread(s32),svm_exec_server_group_4(void);extern s32 sceDisplayWaitVblankStart(void);
s32 adx_group4_thread(void){adx_group4_iteration_count=0;while(!adx_group4_exit_request){svm_exec_server_group_4();sceDisplayWaitVblankStart();adx_group4_iteration_count++;}adx_group4_exit_request=0;sceKernelExitThread(0);return 0;}
void adx_enter_noop(void);void adx_leave_noop(void);void adx_report_error(const char*);
void adxt_SetOutPan(s32,s32,s32);
void adxt_set_output_pan(s32 a,s32 b,s32 c){adx_enter_noop();adxt_SetOutPan(a,b,c);adx_leave_noop();}
extern char D_0894A1C4[],D_0894A1F0[];
typedef struct {u8 pad[0x42];s16 pan[2];} PanState;
s32 adxt_get_output_pan(PanState*p,s32 n){s32 r=0;adx_enter_noop();if(p)r=p->pan[n];else adx_report_error(D_0894A1C4);adx_leave_noop();return r;}
extern s32 adxt_force_center_pan;
s32 adx_output_set_balance_noop(void*,s32);
void adxt_set_output_balance(void*p,s32 n){adx_enter_noop();if(p){if(n < -15)*(s16*)((u8*)p+0x46)=-15;else if(n>15)*(s16*)((u8*)p+0x46)=15;else *(s16*)((u8*)p+0x46)=n;adx_output_set_balance_noop(*(void**)((u8*)p+12),adxt_force_center_pan?0:*(s16*)((u8*)p+0x46));}else adx_report_error(D_0894A1F0);adx_leave_noop();}
