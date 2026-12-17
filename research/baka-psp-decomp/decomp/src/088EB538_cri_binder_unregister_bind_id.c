#define F(p,t,o) (*(t*)((char*)(p)+(o)))
u64 cpk_get_itoc_size(void*,void*);
s32 cpk_has_ready_itoc(s32*a){s32 r;if(*a!=18)r=0;else {r=1;if(cpk_get_itoc_size((char*)a+40,a)==0)r=0;}return r;}
void*cri_binder_find_id_entry(s32);void cri_binder_compact_id_table(void*);void cri_report_error(s32,void*);void cri_report_error_code(s32,void*,s32);
extern char cri_binder_id_list_error[],D_08952630[],cri_binder_no_dpk_warning[];
extern s32 cri_binder_id_count,cri_binder_next_bind_id;extern void *cri_binder_id_table;
void cri_binder_unregister_bind_id(void*a){s32 id=F(a,s32,20);void*p;F(a,s32,20)=0;p=cri_binder_find_id_entry(id);if(p){F(p,s32,0)=0;F(p,s32,4)=0;cri_binder_compact_id_table(p);if(--cri_binder_id_count<0)cri_report_error(0,cri_binder_id_list_error);}}
void*binder_init_work_entries(u32 a,s32 n){s32*p=(void*)__builtin_allegrex_ins(a+31,0,0,5);cri_binder_next_bind_id=1;cri_binder_id_table=p;cri_binder_id_count=0;while(n>0){p[0]=0;p[1]=0;p+=2;n--;}return p;}
s32 cri_binder_calc_dpk_work_parts(s32,s32,s32*,s32*);
s32 cri_binder_get_dpk_work_size(s32 a,s32*b){s32 v[2];s32 r;if(b)*b=0;if(((a==0)|(b==0))==0){if(cri_binder_calc_dpk_work_parts(a,32,&v[0],&v[1])){r=0;*b=v[1]+v[0]+32;}else{cri_report_error(1,cri_binder_no_dpk_warning);r=0;}}else{cri_report_error_code(0,D_08952630,-2);r=-2;}return r;}