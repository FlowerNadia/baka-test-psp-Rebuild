extern s32 cri_ms_notify_arg,cri_ms_change_latch;
extern s32 cri_loader_initialized,cri_loader_primary_pool,cri_loader_secondary_pool,cri_loader_path_capacity;
extern char D_08953628[],D_08953664[];
extern void cri_report_error(s32,char *),cri_fs_shutdown_noop(void),cri_report_error_code(s32,char*,s32),handle_manager_destroy(s32);
s32 cri_loader_destroy_pools(void) __attribute__((noinline));
s32 cri_ms_has_latched_change(void){s32 a=cri_ms_notify_arg,r=1;switch(a){case 1:if(cri_ms_change_latch!=a)goto fail;break;default:goto fail;}return r;fail:r=0;return r;}
s32 cri_loader_finalize(void){if(!cri_loader_initialized){cri_report_error(0,D_08953628);return -1;}cri_loader_destroy_pools();cri_fs_shutdown_noop();cri_loader_initialized=0;return 0;}
s32 cri_loader_destroy_pools(void){cri_loader_path_capacity=0;if(cri_loader_secondary_pool){handle_manager_destroy(cri_loader_secondary_pool);cri_loader_secondary_pool=0;}if(cri_loader_primary_pool){handle_manager_destroy(cri_loader_primary_pool);cri_loader_primary_pool=0;}return 0;}
s32 cri_loader_get_path_capacity(s32 *p){if(!cri_loader_initialized){cri_report_error_code(0,D_08953664,-6);return -6;}*p=cri_loader_path_capacity;return 0;}