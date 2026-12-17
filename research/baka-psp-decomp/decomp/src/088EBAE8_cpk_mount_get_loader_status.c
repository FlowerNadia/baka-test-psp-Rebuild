s32 cri_psp_io_is_write_complete(void*a,s32*b){*b=1;return 0;}
s32 cri_heap_alloc_aligned(s32,s32,s32);s32 cri_allocator_alloc(s32,s32);void cri_report_error(s32,const char*);extern char D_08952724[];
s32 cpk_mount_alloc_work(s32*p,s32 a,s32 unused,s32 b){s32 r; if(!p[88] || !(r=cri_heap_alloc_aligned(p[88],a,b))){if(p[98])r=cri_allocator_alloc(p[98],a+b);else {cri_report_error(0,D_08952724);r=0;}}return r;}
void cri_loader_get_status(s32,void*);
s32 __attribute__((noinline)) cpk_mount_get_loader_status(s32*p){s32 data[4];s32 r=3;if(__builtin_expect(p[1]!=0,1)){cri_loader_get_status(p[1],data);r=data[0];}return r;}
void cri_loader_destroy(s32);
void cpk_mount_finish_loader_close(s32*p){if(p[0]==0x13 && cpk_mount_get_loader_status(p)==2){cri_loader_destroy(p[1]);p[1]=0;}}