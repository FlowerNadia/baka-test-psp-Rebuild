typedef struct {s32 v[6]; s32 data; s32 handle;} Result2;
typedef struct {u8 pad[24];s32 kind;u8 pad2[12];s32 data;} Obj2;
extern void cri_binder_clear_file_info(Result2*);
extern s32 cri_binder_check_initialized(void);
extern s32 cri_binder_lookup_path_internal(Obj2*,s32,s32,Result2*,s32,s32*);
extern void cri_binder_join_paths(s32,s32,s32,s32);
extern s32 cri_binder_get_kind_by_id(s32);
extern void cri_copy_path_if_fits(s32,s32,s32);
s32 cri_binder_find_path_with_buffer(Obj2 *obj,s32 id,Result2 *out,s32 dst,s32 size,s32 *flag){
 Result2 r; s32 f=0; s32 status; s32 *fp=&f;
 if(flag)*flag=0;
 cri_binder_clear_file_info(&r);
 if(cri_binder_check_initialized()==0){
 status=cri_binder_lookup_path_internal(obj,id,0,&r,0,fp);
 if(out)*out=r;
 if(flag)*flag=f;
 if((out==0)|(dst==0))return status;
 {
 if(f!=1){
 if(obj && obj->kind==2 && obj->data!=0)cri_binder_join_paths(dst,size,obj->data,id);
 else cri_copy_path_if_fits(dst,size,id);
 out->data=dst;
 }
 if((r.handle==0)|(status!=0))return status;
 {
 if(cri_binder_get_kind_by_id(out->handle)==3){cri_binder_join_paths(dst,size,out->data,id);out->data=dst;}
 }
 }
 return status;
 }
 if(out)*out=r;
 return -1;
}