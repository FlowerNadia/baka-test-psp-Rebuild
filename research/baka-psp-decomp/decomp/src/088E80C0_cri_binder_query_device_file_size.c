extern s32 cri_io_resolve_device(s32,s32*,s32*);
extern s32 cri_io_exists(s32,s32,s32*);
extern s32 cri_binder_begin_path_open(s32,s32*,s32*,s32*);
extern void cri_binder_wait_for_loader(s32);
extern s32 cri_loader_get_io_handle(s32,s32*);
extern void cri_io_get_size(s32,s32,s64*);
extern void cri_loader_set_auto_close(s32,s32);
extern void cri_loader_load_with_handle(s32,s32,s32,s64,s64,s32,s64);
extern void cri_loader_destroy(s32);
s64 cri_binder_query_device_file_size(s32 arg0){
struct {s32 sp10,sp14,sp18,sp1c,sp20,sp24; s64 result;} v;
v.result=-1;
v.sp1c=0;
if(cri_io_resolve_device(arg0,&v.sp10,&v.sp14)!=0)return -1;
{s32 r=cri_io_exists(v.sp14,arg0,&v.sp18);if((v.sp18!=1)|(r!=0))return -1;}
cri_binder_begin_path_open(arg0,&v.sp1c,&v.sp14,&v.sp20);
if(v.sp20!=0 ||v.sp1c==0)return -1;
cri_binder_wait_for_loader(v.sp1c);
if(cri_loader_get_io_handle(v.sp1c,&v.sp24)==0 && v.sp24!=0)cri_io_get_size(v.sp14,v.sp24,&v.result);
else v.result=-1;
cri_loader_set_auto_close(v.sp1c,1);
cri_loader_load_with_handle(v.sp1c,v.sp24,arg0,0,0,0,0);
cri_binder_wait_for_loader(v.sp1c);cri_loader_destroy(v.sp1c);
return v.result;
}