typedef struct { char pad[40]; char *work; char pad2[8]; void *owned; } Ctx;
extern s32 cri_binder_critical_section;
extern char cri_binder_err_base_path_buffer_too_small[],cri_binder_err_base_path_allocation[],cri_binder_err_null_base_path_node[];
extern s32 libc_cstring_length(const char*);
extern void cri_binder_copy_normalized_path(char*,s32,const char*,s32);
extern void *cri_binder_alloc_work(s32);
extern void cri_binder_free_work(void*);
extern void cri_cs_enter(s32),cri_cs_leave(s32);
extern void cri_report_error(s32,const char*);
extern void cri_report_error_code(s32,const char*,s32);
s32 cri_binder_set_node_base_path(Ctx *p,const char *str,char *work,s32 size){
 void *owned=0,*old; s32 len;
 if(!p){cri_report_error_code(0,cri_binder_err_null_base_path_node,-2);return -2;}
 cri_cs_enter(cri_binder_critical_section);
 old=p->owned;p->work=0;p->owned=0;
 cri_cs_leave(cri_binder_critical_section);
 if(old)cri_binder_free_work(old);
 if(!str)return 0;
 len=libc_cstring_length(str)+1;
 if(work){if(size<len){cri_report_error(0,cri_binder_err_base_path_buffer_too_small);return -2;}}
 else {work=cri_binder_alloc_work(len);if(!work){cri_report_error(0,cri_binder_err_base_path_allocation);return -1;}owned=work;}
 cri_cs_enter(cri_binder_critical_section);p->work=work;p->owned=owned;
 cri_binder_copy_normalized_path(p->work,len,str,libc_cstring_length(str));
 cri_cs_leave(cri_binder_critical_section);return 0;
}