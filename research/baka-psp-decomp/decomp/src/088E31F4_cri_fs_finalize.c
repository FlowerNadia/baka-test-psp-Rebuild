extern s32 cri_fs_initialized,cri_fs_owned_work;
extern char D_08951A00[];
extern void cri_report_error(s32,char*);
extern void cri_fs_pre_finalize_stub(void),cri_fs_shutdown_subsystems(void),cri_fs_set_alloc_callback(s32,s32),cri_fs_free_work(s32);
extern s32 cri_fs_post_finalize(void);
extern s32 cri_fs_set_free_callback(s32,s32);
s32 cri_fs_finalize(void){if(!cri_fs_initialized){cri_report_error(0,D_08951A00);return -1;}cri_fs_pre_finalize_stub();cri_fs_shutdown_subsystems();cri_fs_post_finalize();if(cri_fs_owned_work){cri_fs_free_work(cri_fs_owned_work);cri_fs_owned_work=0;}cri_fs_set_alloc_callback(0,0);cri_fs_set_free_callback(0,0);cri_fs_initialized=0;return 0;}