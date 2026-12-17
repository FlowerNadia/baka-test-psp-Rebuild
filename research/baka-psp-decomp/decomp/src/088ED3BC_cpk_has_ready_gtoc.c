/* identical to cpk_has_ready_itoc (matched), with its names changed by decompdecomp */
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
u64 cpk_get_gtoc_size(void*);
s32 cpk_has_ready_gtoc(void*a){if(F(a,s32,0)==18){if(cpk_get_gtoc_size((char*)a+40))return 1;}return 0;}
void*cri_binder_find_id_entry(s32);void cri_binder_compact_id_table(void*);void cri_report_error(s32,void*);void cri_report_error_code(s32,void*,s32);
extern char cri_binder_id_list_error[],D_08952630[],cri_binder_no_dpk_warning[];
extern s32 cri_binder_id_count,cri_binder_next_bind_id;extern void *cri_binder_id_table;
void cri_binder_unregister_bind_id(void*a){s32 id=F(a,s32,20);void*p;F(a,s32,20)=0;p=cri_binder_find_id_entry(id);if(p){F(p,s32,0)=0;F(p,s32,4)=0;cri_binder_compact_id_table(p);if(--cri_binder_id_count<0)cri_report_error(0,cri_binder_id_list_error);}}
void*binder_init_work_entries(u32 a,s32 n){s32*p=(void*)__builtin_allegrex_ins(0,a+31,0,5);cri_binder_next_bind_id=1;cri_binder_id_table=p;cri_binder_id_count=0;if(n>0)do{p[0]=0;p[1]=0;p+=2;n--;}while(n!=0);return p;}
s32 cri_binder_calc_dpk_work_parts(void*,s32,s32*,s32*);
s32 cri_binder_get_dpk_work_size(void*a,s32*b){s32 v[2];if(b)*b=0;if((a==0)|(b==0)){cri_report_error_code(0,D_08952630,-2);return -2;}if(!cri_binder_calc_dpk_work_parts(a,32,&v[0],&v[1])){cri_report_error(1,cri_binder_no_dpk_warning);return 0;}*b=v[1]+v[0]+32;return 0;}