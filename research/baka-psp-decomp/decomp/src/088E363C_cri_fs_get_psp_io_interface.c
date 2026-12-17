extern s32 D_08AE6DE4;
extern void (*D_08AE6DE8)(s32,s32);
extern char D_08951A9C[],D_08951AE0[];
extern s32 cri_psp_io_get_interface(void);
extern void cri_binder_get_group_selection(s32 *,s32 *,s32 *);
extern void cri_binder_set_group_selection(s32,s32);
extern void cri_report_error(s32,char *);
extern void cri_loader_set_open_error_retry(s32);
extern void cri_report_error_code(s32,char *,s32);
s32 cri_fs_set_path_pair_enable_callback(s32 a){D_08AE6DE4=a;return 0;}
s32 cri_fs_get_psp_io_interface(s32 *a){if(a)*a=cri_psp_io_get_interface();return 0;}
s32 cri_fs_disable_path_pair(void){s32 a,b,c;cri_binder_get_group_selection(&a,&b,&c);if(!a){cri_report_error(0,D_08951A9C);return -1;}if(D_08AE6DE8)D_08AE6DE8(b,c);cri_binder_set_group_selection(0,0);return 0;}
s32 cri_fs_set_open_error_retry(s32 a){if((u32)(a+1)<2){cri_loader_set_open_error_retry(a);return 0;}cri_report_error_code(0,D_08951AE0,-2);return -2;}