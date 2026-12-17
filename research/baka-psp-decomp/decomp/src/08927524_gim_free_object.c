/* identical to gmo_free_pool0 (matched), with its names changed by decompdecomp */
void gim_pool_free(s32,void*);s32 gmo_pool_alloc(s32,void*);
void gim_free_object(void *a){if(a)gim_pool_free(0,a);}
s32 gmo_alloc_pool2(void *a){s32 r=0;if(a)r=gmo_pool_alloc(2,a);return r;}
s32 gmo_alloc_pool1(void *a){s32 r=0;if(a)r=gmo_pool_alloc(1,a);return r;}
s32 gmo_alloc_pool0(void *a){s32 r=0;if(a)r=gmo_pool_alloc(0,a);return r;}