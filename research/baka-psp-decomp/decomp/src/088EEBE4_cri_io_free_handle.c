extern void *cri_io_handle_pool;
extern void handle_manager_free(void*,void*);
void cri_io_free_handle(void *p){if(cri_io_handle_pool)handle_manager_free(cri_io_handle_pool,p);}