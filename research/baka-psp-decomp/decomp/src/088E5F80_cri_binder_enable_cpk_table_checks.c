extern s32 cri_binder_bind_cpk_internal(s32,s32,void*,s32,s32,s32,s32);
extern s32 cri_binder_format_member_id(s32,s32,void*);
extern void *cri_binder_lookup_bind_id();
extern s32 cpk_mount_enable_table_checks(s32);
extern void cri_report_error(s32,char*);
extern void cri_report_error_code(s32,char*,s32);
extern char D_08951FDC[],D_08951FE8[],D_08952004[];
extern void cri_binder_find_path(s32,s32,void*,s32);
extern void cri_binder_build_source_path(void*,s32,s32,s32);
extern s32 libc_cstring_length(s32);
#define W(p,n) (*(s32*)((char*)(p)+(n)))
s32 cri_binder_enable_cpk_table_checks(void){void*p=cri_binder_lookup_bind_id();s32 t;
if(!p){cri_report_error_code(0,D_08951FDC,-2);return -2;}t=W(p,60);
if((W(p,28)!=2)|(t==0)){cri_report_error(0,D_08951FE8);return -1;}
if(!cpk_mount_enable_table_checks(t+32)){cri_report_error(0,D_08952004);return -1;}return 0;}