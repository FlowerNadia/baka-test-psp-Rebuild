extern s32 cri_binder_probe_cpk_work_size(s32,void*,s32,s32,void*);
extern void cri_binder_add_aux_path_work(s32,void*);
extern s32 cri_binder_format_member_id(s32,s32,void*);
extern void *cri_binder_lookup_bind_id(s32);
extern s32 cri_binder_get_checked_cpk_work(void*,char*,s32);
extern void cri_report_error_code(s32,char*,s32);
extern s32 cri_binder_check_initialized(void);
extern void cri_binder_find_id(s32,s32,void*,s32*);
extern char D_08952550[],D_0895229C[];
s32 cri_binder_probe_cpk_aux_work_size(s32 a,s32 b,s32 c,void*d,s32 e,s32 f,void*g){s32 r=cri_binder_probe_cpk_work_size(c,d,e,f,g);if(r)return r;cri_binder_add_aux_path_work(b,g);return 0;}
s32 cri_binder_has_checked_source_by_id(s32 a,s32*p){void*t;s32 r;if(p)*p=0;t=cri_binder_lookup_bind_id(a);if((t==0)|(p==0)){cri_report_error_code(0,D_08952550,-2);r=-2;}else{r=0;if(cri_binder_get_checked_cpk_work(t,D_08952550,-2))*p=1;}return r;}
s32 cri_binder_probe_cpk_work_size_by_id(s32 a,s32 b,s32 c,s32 d,void*e){s32 v[4];s32 r=-1;if(cri_binder_format_member_id(a,b&65535,v))r=cri_binder_probe_cpk_work_size(a,v,c,d,e);return r;}
s32 cri_binder_get_size_by_id(s32 a,s32 b,s64*out){s32 data[8],ok=0; s32 r;b&=65535;if(out)*out=-1LL;r=-1;if(!cri_binder_check_initialized()){if(out){cri_binder_find_id(a,b,data,&ok);r=-1;if(ok){*out=(u32)data[5];r=0;}}else{cri_report_error_code(0,D_0895229C,-2);r=-2;}}return r;}