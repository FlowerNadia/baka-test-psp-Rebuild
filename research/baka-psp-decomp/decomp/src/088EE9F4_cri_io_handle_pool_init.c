extern s32 cri_io_pool_initialized,cri_io_handle_pool;
extern char D_08952E78[],D_08952EA4[];
extern void cri_report_error(s32,char*);
extern void cri_report_error_code(s32,char*,s32);
extern s32 cri_io_handle_pool_work_size(s32);
extern void cri_io_handle_pool_shutdown(void);
extern s32 cri_psp_io_handle_size(void);
extern void *memset(void*,s32,s32);
extern s32 handle_manager_create(s32,s32,void*,s32);
void cri_io_handle_pool_init(s32 a,void*b,s32 c){s32 n;if(cri_io_pool_initialized){cri_report_error(0,D_08952E78);return;}cri_io_pool_initialized=1;if(c<cri_io_handle_pool_work_size(a)){cri_report_error_code(0,D_08952EA4,-3);cri_io_handle_pool_shutdown();return;}if((b==0)|(c<1))return;memset(b,0,c);n=cri_psp_io_handle_size();if(n<24)n=24;cri_io_handle_pool=handle_manager_create(n,a,b,c);}