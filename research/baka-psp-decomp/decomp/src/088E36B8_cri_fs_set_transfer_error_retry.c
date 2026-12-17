extern s32 D_08AE6DE8,cri_fs_initialized,cri_fs_owned_work;
extern volatile s32 D_08962D54;
extern char D_08951AEC[],D_08951A00[];
extern void cri_loader_set_transfer_error_retry(s32),cri_report_error_code(s32,char*,s32),cri_report_error(s32,char*);
extern s32 cri_allocator_set_free(s32,s32,s32);
extern void cri_fs_pre_finalize_stub(s32,char*),cri_fs_shutdown_subsystems(void),cri_fs_post_finalize(void),cri_fs_set_alloc_callback(s32,s32),cri_fs_free_work(s32);
s32 cri_fs_set_path_pair_disable_callback(s32 a){D_08AE6DE8=a;return 0;}
s32 cri_fs_set_transfer_error_retry(s32 a){if((u32)(a+1)<2){cri_loader_set_transfer_error_retry(a);return 0;}cri_report_error_code(0,D_08951AEC,-2);return -2;}
s32 cri_fs_set_free_callback(s32 a,s32 b){return cri_allocator_set_free(D_08962D54,a,b);}
s32 cri_fs_finalize(void){if(cri_fs_initialized){cri_fs_pre_finalize_stub(0,D_08951A00);cri_fs_shutdown_subsystems();cri_fs_post_finalize();if(cri_fs_owned_work){cri_fs_free_work(cri_fs_owned_work);cri_fs_owned_work=0;}cri_fs_set_alloc_callback(0,0);cri_fs_set_free_callback(0,0);cri_fs_initialized=0;return 0;}cri_report_error(0,D_08951A00);return -1;}