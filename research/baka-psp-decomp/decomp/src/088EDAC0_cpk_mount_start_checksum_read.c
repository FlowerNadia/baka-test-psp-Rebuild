typedef struct {u8 pad[0x194];s32 error; s32 a,b,c;u8 pad2[4];u64 offset;} Cpk;
extern s32 cpk_mount_align_up_32(s32);
extern void *cpk_mount_alloc_table_buffer(Cpk*,s32,s32);
extern void cpk_mount_free_table_buffer(Cpk*,s32);
extern s32 cri_loader_load_with_handle(s32,s32,s32,u64,s64,void*,s64);
extern u64 cpk_get_toc_offset(void*),cpk_get_itoc_offset(void*),cpk_get_gtoc_offset(void*);
extern s32 cpk_get_toc_size(void*),cpk_get_itoc_size(void*),cpk_get_gtoc_size(void*);
extern void cri_report_error_arg(s32,const char*,s32);
extern char D_08952B80[],D_08952BBC[];
s32 cpk_mount_start_checksum_read(Cpk *p,s32 type) {
u64 off=0; s32 size=0; void *buf;
if(type==1){off=cpk_get_itoc_offset((u8*)p+0x28);size=cpk_get_itoc_size((u8*)p+0x28);}
else if(type==0){off=cpk_get_toc_offset((u8*)p+0x28);size=cpk_get_toc_size((u8*)p+0x28);}
else if(type==2){off=cpk_get_gtoc_offset((u8*)p+0x28);size=cpk_get_gtoc_size((u8*)p+0x28);}
size=cpk_mount_align_up_32(size);
buf=cpk_mount_alloc_table_buffer(p,0,size);
if(!buf){p->error=1;cri_report_error_arg(1,D_08952BBC,type);return 3;}
if(cri_loader_load_with_handle(p->a,p->b,p->c,p->offset+off,(s64)size,buf,(s64)size)!=-1)return 1;
cpk_mount_free_table_buffer(p,0);
p->error=1;cri_report_error_arg(1,D_08952B80,type);return 3;
}
