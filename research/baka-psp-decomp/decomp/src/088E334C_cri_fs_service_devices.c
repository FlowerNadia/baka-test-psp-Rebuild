/* identical to adxt_decinfo_nonzero_pair_noop (matched), with its names changed by decompdecomp */
extern void cri_fs_service_read_guarded(void);
extern void cri_fs_service_decode_guarded(void);
extern void adx_report_error(char *);
extern s32 adx_output_get_pause(void *);
extern char D_0894A570[],D_0894A598[],D_0894A540[];
void cri_fs_service_devices(void){cri_fs_service_read_guarded();cri_fs_service_decode_guarded();}
void adxt_validate_range_args(void *p,s32 a,s32 b){cri_fs_service_read_guarded();if(!p)adx_report_error(D_0894A570);else if(a<0 || b<=0)adx_report_error(D_0894A598);cri_fs_service_decode_guarded();}
s32 adxt_get_file_stream(s32 *p){s32 r;cri_fs_service_read_guarded();r=p[2];cri_fs_service_decode_guarded();return r;}
s32 adxt_GetStatPause(void **p){s32 r=0;cri_fs_service_read_guarded();if(!p)adx_report_error(D_0894A540);else r=adx_output_get_pause(p[3]);cri_fs_service_decode_guarded();return r;}