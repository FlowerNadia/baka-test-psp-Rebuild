extern s32 cri_binder_calc_cpk_base_work_size(void*,s32),cri_binder_format_member_id(s32,u16,void*),libc_cstring_length(const char*);
void cri_binder_calc_cpk_work_with_header(void*p){cri_binder_calc_cpk_base_work_size(p,1);}
s32 cri_binder_calc_cpk_id_work_size(s32 a,u16 b,void*p){s32 info[4];if(!cri_binder_format_member_id(a,b,info))return -1;return cri_binder_calc_cpk_base_work_size(p,0);}
void cri_binder_calc_cpk_path_work_size(s32 a,s32 b,void*p){cri_binder_calc_cpk_base_work_size(p,0);}
void cri_binder_add_aux_path_work(char*p,s32*out){s32 n=256;if(p)n=libc_cstring_length(p)+1;*out=*out+n+0x158;}