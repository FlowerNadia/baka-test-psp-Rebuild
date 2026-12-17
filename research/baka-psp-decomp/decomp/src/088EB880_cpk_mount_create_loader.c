typedef struct {s32 h;char pad[44];s64 pos;} FObj;
extern s64 cri_native_io_lseek(s32,s64,s32);extern s32 cri_native_io_write(s32,s32,s32);
s32 cri_psp_io_write(FObj*p,s64 off,s64 size,s32 buf){s32 t;p->pos=0;if(cri_native_io_lseek(p->h,off,0)<0)return -1;t=cri_native_io_write(p->h,buf,(s32)size);if(t<0)return -1;p->pos=t;return 0;}
extern s32 cri_loader_create_secondary_wrapper(void*);extern void cri_loader_set_auto_close(s32,s32);
s32 cpk_mount_create_loader(void*p){if(*(s32*)((char*)p+4))return -1;if(cri_loader_create_secondary_wrapper((char*)p+4))return -1;cri_loader_set_auto_close(*(s32*)((char*)p+4),0);return 0;}
s32 cpk_mount_align_up_32(s32 a){if(a&31)a=__builtin_allegrex_ins(a,0,0,5)+32;return a;}
extern s32 cri_binder_id_count;extern u32 *cri_binder_id_table;
u32 *cri_binder_find_id_entry(u32 a){s32 m,hi,lo;u32*p,v;u32*base=cri_binder_id_table;hi=cri_binder_id_count-1;lo=0;p=0;if(a){if(hi<0)return 0;{again:m=(lo+hi)/2;p=base+m*2;v=*p;if(v!=a){if(v<a)lo=m+1;else hi=m-1;if(hi<lo)p=0;else goto again;}}}return p;}