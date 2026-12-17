typedef struct { s32 a[6]; s32 type; s32 b[3]; s32 handle; } Ctx9240;
typedef struct { s32 a[5]; u32 size; s32 b; s32 ready; } Info9240;
extern char D_08952290[];
extern void memset(void*,s32,s32);
extern s32 cri_binder_check_initialized(void);
extern void cri_binder_clear_file_info(void*);
extern void cri_binder_join_paths(void*,s32,s32,s32);
extern void cri_binder_build_source_path(void*,s32,void*,s32);
extern s64 cri_binder_query_device_file_size(void*);
extern void cri_binder_find_path(void*,s32,void*,s32*);
extern void cri_report_error_code(s32,void*,s32);
s32 cri_binder_get_size_by_path(Ctx9240 *arg0,s32 arg1,s64 *arg2) {
struct {Info9240 info; char buf[512]; s32 found;} frame;
#define info frame.info
#define buf frame.buf
#define found frame.found
found=0; Ctx9240 *ctx=arg0; s64 result=-1;
memset(buf,0,512);
if(arg2)*arg2=result;
if((arg2==0)|(arg1==0)){cri_report_error_code(0,D_08952290,-2);return -2;}
if(cri_binder_check_initialized())ctx=0;
if(ctx){
cri_binder_find_path(arg0,arg1,&info,&found);
if(found && info.ready){*arg2=info.size;return 0;}
}else cri_binder_clear_file_info(&info);
if((found!=1)&(ctx!=0)){
if(ctx->type==2 && ctx->handle){cri_binder_join_paths(buf,512,ctx->handle,arg1);goto done;}
}
cri_binder_build_source_path(&info,arg1,buf,512);
done:
result=cri_binder_query_device_file_size(buf);*arg2=result;return result<0 ? -1:0;
}