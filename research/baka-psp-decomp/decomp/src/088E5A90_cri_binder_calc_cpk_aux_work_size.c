extern s32 cri_binder_calc_cpk_base_work_size(void*,s32);
extern void cri_binder_add_aux_path_work(s32,void*);
s32 cri_binder_calc_cpk_aux_work_size(s32 a,s32 b,s32 c,s32 d,void *p){s32 r=cri_binder_calc_cpk_base_work_size(p,0);if(r)return r;cri_binder_add_aux_path_work(b,p);return 0;}