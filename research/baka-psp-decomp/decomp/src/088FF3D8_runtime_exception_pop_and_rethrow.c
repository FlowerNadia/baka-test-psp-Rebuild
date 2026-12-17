/* identical to adxt_decinfo_nonzero_pair_noop (matched), with its names changed by decompdecomp */
extern void runtime_exception_pop_frame(void);
extern void runtime_exception_rethrow(void);
extern void adx_report_error(char *);
extern s32 adx_output_get_pause(void *);
extern char D_0894A570[],D_0894A598[],D_0894A540[];
void runtime_exception_pop_and_rethrow(void){runtime_exception_pop_frame();runtime_exception_rethrow();}
void adxt_validate_range_args(void *p,s32 a,s32 b){runtime_exception_pop_frame();if(!p)adx_report_error(D_0894A570);else if(a<0 || b<=0)adx_report_error(D_0894A598);runtime_exception_rethrow();}
s32 adxt_get_file_stream(s32 *p){s32 r;runtime_exception_pop_frame();r=p[2];runtime_exception_rethrow();return r;}
s32 adxt_GetStatPause(void **p){s32 r=0;runtime_exception_pop_frame();if(!p)adx_report_error(D_0894A540);else r=adx_output_get_pause(p[3]);runtime_exception_rethrow();return r;}