extern s32 cri_extension_open_hook; extern char D_08953B98[];
s32 cri_read_job_get_result_size(s32,char*,s32);
void cri_report_error_code(s32,char*,s32);
s32 handle_manager_work_size(s32,s32);
typedef struct {char pad[0x90];s32 handle;char pad94[8];s32 active;} FileObj;
s32 cri_loader_get_result_size(FileObj*,s32*) __attribute__((noinline));
s32 cri_get_extension_open_hook(void){return cri_extension_open_hook;}
s32 cri_loader_get_result_size_i64(FileObj *p,s64 *out){s32 value; s32 result=cri_loader_get_result_size(p,&value);*out=value;return result;}
s32 cri_loader_get_result_size(FileObj *p,s32 *out){s32 local; s32 *v=out?out:&local;*v=-1;
if(p){if(p->active==0)*v=0;else *v=cri_read_job_get_result_size(p->handle,D_08953B98,-2);return 0;}
cri_report_error_code(0,D_08953B98,-2);return -2;}
s32 cri_group_loader_work_size(s32 a,s32 b){s32 r=0;if(a>0)r=handle_manager_work_size(0x2B8,a);if(b>0)r+=handle_manager_work_size(0x10,b);return r;}