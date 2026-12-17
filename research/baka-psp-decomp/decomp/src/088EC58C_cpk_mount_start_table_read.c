typedef struct {u8 pad[0x28];u8 data[0x128];s64 value;} C58;
extern s64 cpk_get_itoc_offset(void*),cpk_get_toc_offset(void*),cpk_get_gtoc_offset(void*);
extern s32 cpk_get_itoc_size(void*),cpk_get_toc_size(void*),cpk_get_gtoc_size(void*);
extern s32 cpk_mount_align_up_32(s32),cpk_mount_alloc_table_buffer(void*,s32,s32),cpk_mount_submit_read(void*,s32,s64);
extern void cpk_mount_report_work_shortage(void*);
s32 cpk_mount_start_table_read(C58 *p,s32 a,s32 mode){
 s32 n=0,r,ret,t,m=-1;
 switch(mode){
 case 2:p->value=cpk_get_itoc_offset(p->data);a=10;n=cpk_get_itoc_size(p->data);break;
 case 0:p->value=cpk_get_toc_offset(p->data);a=6;n=cpk_get_toc_size(p->data);break;
 case 1:p->value=cpk_get_gtoc_offset(p->data);a=8;n=cpk_get_gtoc_size(p->data);break;
 }
 n=cpk_mount_align_up_32(n);
 r=cpk_mount_alloc_table_buffer(p,mode,n);
 if(r){
  t=cpk_mount_submit_read(p,r,(s64)n);
  ret=(t!=m)?a:m;
 } else {
  cpk_mount_report_work_shortage(p);
  ret=m;
 }
 return ret;
}