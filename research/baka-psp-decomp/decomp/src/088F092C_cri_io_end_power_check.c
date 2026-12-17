/* identical to adxt_decinfo_nonzero_pair_noop (matched), with its names changed by decompdecomp */
extern void sceKernelCheckCallback(void);
extern void cri_power_get_event_flags(void);
extern void adx_report_error(char *);
extern s32 adx_output_get_pause(void *);
extern char D_0894A570[],D_0894A598[],D_0894A540[];
void cri_io_end_power_check(void){sceKernelCheckCallback();cri_power_get_event_flags();}
void adxt_validate_range_args(void *p,s32 a,s32 b){sceKernelCheckCallback();if(!p)adx_report_error(D_0894A570);else if(a<0 || b<=0)adx_report_error(D_0894A598);cri_power_get_event_flags();}
s32 adxt_get_file_stream(s32 *p){s32 r;sceKernelCheckCallback();r=p[2];cri_power_get_event_flags();return r;}
s32 adxt_GetStatPause(void **p){s32 r=0;sceKernelCheckCallback();if(!p)adx_report_error(D_0894A540);else r=adx_output_get_pause(p[3]);cri_power_get_event_flags();return r;}