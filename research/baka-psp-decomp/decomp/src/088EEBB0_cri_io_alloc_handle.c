s32 handle_manager_alloc(s32,s32);extern s32 cri_io_handle_pool;
s32 cri_io_alloc_handle(s32 a){s32 r=0; s32 p=cri_io_handle_pool;if(__builtin_expect(p!=0,1))r=handle_manager_alloc(p,a);return r;}