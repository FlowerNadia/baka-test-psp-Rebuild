extern s32 cri_io_pool_initialized;extern void *cri_io_handle_pool;extern char D_08952EB0[];
void cri_report_error(s32,char*,...);void handle_manager_destroy(void*);
void cri_io_handle_pool_shutdown(void){if(!cri_io_pool_initialized){cri_report_error(0,D_08952EB0);return;}if(cri_io_handle_pool){handle_manager_destroy(cri_io_handle_pool);cri_io_handle_pool=0;}cri_io_pool_initialized=0;}