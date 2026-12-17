extern void cri_fs_get_mount_config(s32,void*);
extern s32 cpk_mount_header_work_size(s32);
s32 cri_binder_get_cpk_header_work_size(void){s32 a[8];cri_fs_get_mount_config(0,a);return cpk_mount_header_work_size(a[6]);}
extern char D_08951F40[];
extern s32 cpk_has_default_allocator(void*,s32);
extern void cri_report_error_code(void*,s32);
s32 cri_binder_calc_cpk_base_work_size(s32 *p,s32 flag){s32 n=0,r;if(p){if(!cpk_has_default_allocator(D_08951F40,-2)||flag)n=cri_binder_get_cpk_header_work_size();*p=n+0x328;r=0;}else{cri_report_error_code(D_08951F40,-2);r=-2;}return r;}
extern void cri_binder_add_aux_path_work(s32,void*);
s32 cri_binder_calc_cpk_aux_work_size(s32 a,s32 b,s32 c,s32 d,void *p){s32 r=cri_binder_calc_cpk_base_work_size(p,0);if(!r){cri_binder_add_aux_path_work(b,p);r=0;}return r;}
extern void cri_binder_join_paths(s32,s32,s32,s32);
extern void cri_binder_build_source_path(s32,s32,s32);
void cri_binder_resolve_mount_path(void *a,s32 b,s32 c,s32 d,s32 e,s32 f){
s32 v;if((d!=1)&(a!=NULL)){if(*(s32*)((u8*)a+24)==2){v=*(s32*)((u8*)a+40);if(v){cri_binder_join_paths(e,f,v,b);return;}}}cri_binder_build_source_path(c,e,f);
}