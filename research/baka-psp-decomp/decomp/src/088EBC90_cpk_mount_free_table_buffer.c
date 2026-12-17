extern char D_08952748[],D_08952768[];
extern s32 cri_heap_pointer_if_in_bounds(s32);
extern void cri_allocator_free(s32,s32),cri_heap_free_last(s32,s32),cri_report_error(s32,char*);
extern u32 cri_align_up_u32(u32,u32);
extern s32 cpk_mount_alloc_work(void*,s32,char*,s32,s32);
void cpk_mount_free_work(void *p,s32 a) __attribute__((noinline));
void cpk_mount_free_work(void*p,s32 a){s32 x;if(!cri_heap_pointer_if_in_bounds(*(s32*)((char*)p+0x160))){x=*(s32*)((char*)p+0x188);if(x)cri_allocator_free(x,a);else cri_report_error(0,D_08952748);}else cri_heap_free_last(*(s32*)((char*)p+0x160),a);}
void cpk_mount_free_table_buffer(void*p,s32 i){s32*q=(s32*)((char*)p+i*8);cpk_mount_free_work(p,q[2]);q[3]=0;q[2]=0;}
void cpk_mount_alloc_table_buffer(void*p,s32 i,s32 a){s32*q=(s32*)((char*)p+i*8);s32 x=cpk_mount_alloc_work(p,a,D_08952768,*(s32*)((char*)p+0x190),0);q[2]=x;q[3]=cri_align_up_u32(x,*(s32*)((char*)p+0x190));}
s32 cri_mem_io_is_read_complete(void*p,s32*out){*out=1;return 0;}