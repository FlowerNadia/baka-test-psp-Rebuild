extern void cri_binder_bind_files_internal(int,int,int,int,int,int,int);
void cri_binder_bind_single_file(int a,int b,int c,int d,int e,int f){cri_binder_bind_files_internal(a,b,c,1,d,e,f);}
void cri_binder_bind_file_list(int a,int b,int c,int d,int e,int f){cri_binder_bind_files_internal(a,b,c,-1,d,e,f);}
extern char D_0895217C[];
extern void cri_report_error_code(int,char*,int);
int cri_binder_calc_directory_work_size(int a,int b,int *p){if(p){*p=72;return 0;}cri_report_error_code(0,D_0895217C,-2);return -2;}
extern int cpk_mount_get_io_handle(void*);
extern void cri_io_resolve_device(int,int*,int*);
extern void cri_io_get_size(int,int,int*);
int cri_binder_aux_size_matches(char *p){
int a,b,c,t,r=0;int v=*(int*)(p+0x14);char *q=*(char**)(p+0x1e0);
if(v)r=v==*(int*)(q+0x1c);
else{t=cpk_mount_get_io_handle(p+0x20);cri_io_resolve_device(*(int*)(p+0x1d0),&a,&b);
if(!((b==0)|(t==0))){cri_io_get_size(b,t,&c);r=c==*(int*)(q+0x1c);}}
return r;}