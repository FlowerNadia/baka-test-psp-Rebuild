/* identical to adxt_decinfo_nonzero_pair_noop (matched), with its names changed by decompdecomp */
extern void crifs_shutdown_binder_registry(void);
extern void crifs_release_stream_pool(void);
extern void adx_report_error(char *);
extern s32 adx_output_get_pause(void *);
extern char D_0894A570[],D_0894A598[],D_0894A540[];
void crifs_shutdown(void){crifs_shutdown_binder_registry();crifs_release_stream_pool();}
void adxt_validate_range_args(void *p,s32 a,s32 b){crifs_shutdown_binder_registry();if(!p)adx_report_error(D_0894A570);else if(a<0 || b<=0)adx_report_error(D_0894A598);crifs_release_stream_pool();}
s32 adxt_get_file_stream(s32 *p){s32 r;crifs_shutdown_binder_registry();r=p[2];crifs_release_stream_pool();return r;}
s32 adxt_GetStatPause(void **p){s32 r=0;crifs_shutdown_binder_registry();if(!p)adx_report_error(D_0894A540);else r=adx_output_get_pause(p[3]);crifs_release_stream_pool();return r;}