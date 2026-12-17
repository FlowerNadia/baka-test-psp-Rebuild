typedef struct Bind {s32 pad[6];s32 kind,state;s32 gap[7];void *sub;} Bind;
extern Bind *cri_binder_lookup_bind_id(s32);
extern s32 cri_binder_get_checked_cpk_work(Bind*);
extern void cri_report_error_code(s32,const char*,s32);
extern char D_089520BC[],D_089520C8[];
s32 cri_binder_file_has_checked_source(s32 *a,s32*out){Bind*p;if(!out){cri_report_error_code(0,D_089520BC,-2);return -2;}*out=0;p=cri_binder_lookup_bind_id(a[7]);if(!p){cri_report_error_code(1,D_089520C8,-2);return 0;}if(cri_binder_get_checked_cpk_work(p))*out=1;return 0;}