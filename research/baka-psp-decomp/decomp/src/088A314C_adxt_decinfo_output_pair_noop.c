/* identical to adxt_decinfo_nonzero_pair_noop (matched), with its names changed by decompdecomp */
extern void adx_enter_noop(void);
extern void adx_leave_noop(void);
extern void adx_report_error(char *);
extern s32 adx_output_get_pause(void *);
extern char D_0894A570[],D_0894A598[],D_0894A540[];
void adxt_decinfo_output_pair_noop(void){adx_enter_noop();adx_leave_noop();}
void adxt_validate_range_args(void *p,s32 a,s32 b){adx_enter_noop();if(!p)adx_report_error(D_0894A570);else if(a<0 || b<=0)adx_report_error(D_0894A598);adx_leave_noop();}
s32 adxt_get_file_stream(s32 *p){s32 r;adx_enter_noop();r=p[2];adx_leave_noop();return r;}
s32 adxt_GetStatPause(void **p){s32 r=0;adx_enter_noop();if(!p)adx_report_error(D_0894A540);else r=adx_output_get_pause(p[3]);adx_leave_noop();return r;}