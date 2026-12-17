/* identical to adxt_set_lsc_service_callbacks (matched), with its names changed by decompdecomp */
extern s32 adxt_before_output_callback,adxt_before_output_user,adxt_after_output_callback,adxt_after_output_user;
void adxt_set_output_service_callbacks(s32 a,s32 b,s32 c,s32 d){adxt_before_output_callback=a;adxt_before_output_user=b;adxt_after_output_callback=c;adxt_after_output_user=d;}
extern void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(const char*);
extern char D_0894A450[],D_0894A480[],D_0894A4AC[];
void adxt_ClearErrCode(void *p){adx_enter_noop();if(p){*(s16*)((u8*)p+0x60)=0;*(s32*)((u8*)p+0x64)=0;*(s16*)((u8*)p+0x68)=0;*(s16*)((u8*)p+0x6a)=0;}else adx_report_error(D_0894A450);adx_leave_noop();}
s32 adxt_GetLpCnt(void *p){s32 r=-1;adx_enter_noop();if(p)r=*(s32*)((u8*)p+0x4c);else adx_report_error(D_0894A480);adx_leave_noop();return r;}
s32 adxt_GetInputSj(void *p){s32 r=0;adx_enter_noop();if(p)r=*(s32*)((u8*)p+0x14);else adx_report_error(D_0894A4AC);adx_leave_noop();return r;}