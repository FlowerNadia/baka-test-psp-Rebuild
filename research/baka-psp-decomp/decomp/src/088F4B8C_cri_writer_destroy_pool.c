extern void handle_manager_destroy(s32);
extern volatile s32 cri_writer_pool,cri_writer_extra_bytes;
s32 cri_writer_destroy_pool(void){cri_writer_extra_bytes=0;if(cri_writer_pool){handle_manager_destroy(cri_writer_pool);cri_writer_pool=0;}return 0;}