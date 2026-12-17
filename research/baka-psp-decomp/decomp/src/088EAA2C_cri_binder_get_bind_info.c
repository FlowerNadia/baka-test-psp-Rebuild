extern s32 cri_binder_estimate_cpk_work_size(s32,s32,s32,s32*);extern void cri_binder_add_aux_path_work(s32,s32*);
s32 cri_binder_estimate_cpk_aux_work_size(s32 a,s32 b,s32 c,s32*d){s32 r=cri_binder_estimate_cpk_work_size(a,b,c,d);if(!r){cri_binder_add_aux_path_work(0,d);r=0;}return r;}
extern void *D_08AE7054;extern char D_08952574[],D_089525B0[];extern void *cri_allocator_alloc(void*,s32);extern void cri_report_error(s32,char*);
void *cri_binder_alloc_work(s32 size){void*p;if(!D_08AE7054){cri_report_error(0,D_08952574);return 0;}p=cri_allocator_alloc(D_08AE7054,size);if(!p)cri_report_error(0,D_089525B0);return p;}
extern char D_08952568[],D_0895255C[];extern void cri_report_error_code(s32,char*,s32);extern void cri_fs_get_mount_config(s32,void*);extern s32 cpk_mount_estimate_work_size(void*,s32);
s32 cri_binder_estimate_cpk_work_size(s32 a,s32 b,s32 c,s32*d){struct {s32 b,a,c;} in; s32 out[8];if(d){in.b=b;in.a=a;in.c=c;cri_fs_get_mount_config(0,out);*d=cpk_mount_estimate_work_size(&in,out[6])+0x328;return 0;}cri_report_error_code(0,D_08952568,-2);return -2;}
extern s32 cri_binder_lookup_bind_id(s32);extern s32 cri_binder_fill_bind_info(s32,void*,s32);
s32 cri_binder_get_bind_info(s32 a,void*b){s32 p=cri_binder_lookup_bind_id(a);if((p==0)|(b==0)){cri_report_error_code(0,D_0895255C,-2);return -2;}return cri_binder_fill_bind_info(p,b,0);}