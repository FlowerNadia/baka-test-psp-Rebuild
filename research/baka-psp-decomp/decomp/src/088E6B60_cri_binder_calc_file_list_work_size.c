typedef struct Bind {s32 pad[6];s32 kind,state;s32 gap[7];void *sub;} Bind;
extern Bind *cri_binder_lookup_bind_id(s32);
extern s32 cri_binder_get_checked_cpk_work(Bind*);
extern void cri_report_error_code(s32,const char*,s32),cri_report_error(s32,const char*);
extern char D_089520BC[],D_089520C8[],D_089520D4[],D_089520E0[],D_089521D8[],D_0895221C[];
s32 cri_binder_file_has_checked_source(s32 *a,s32*out){s32 r;Bind*p;if(out){*out=0;p=cri_binder_lookup_bind_id(a[7]);if(p){if(cri_binder_get_checked_cpk_work(p))*out=1;r=0;}else{cri_report_error_code(1,D_089520C8,-2);r=0;}}else{cri_report_error_code(0,D_089520BC,-2);r=-2;}return r;}
typedef struct {s32 kind;char pad[48];s32 value;} Sub;
s32 cri_binder_get_aux_error(s32 a,s32*out){Bind*p;Sub*q;s32 r;if(out)*out=0;p=cri_binder_lookup_bind_id(a);if(((p==0)|(out==0))==0){if(p->state!=3)return -1;q=*(Sub**)((char*)p->sub+0x1E0);if(!q)return -1;if(q->kind!=2)*out=q->value;r=0;}else{cri_report_error_code(0,D_089520D4,-2);r=-2;}return r;}
extern void memset(void*,s32,s32),cri_binder_next_path_token(void*,s32,s8**);
s32 cri_binder_calc_file_list_work_size(s32 unused,s8*text,s32*out){char buf[256];s8*p=text;s32 n,r;memset(buf,0,256);if(out){n=0;if(*p){s8 **pp=&p;do{cri_binder_next_path_token(buf,255,pp);n++;}while(*p);}r=0;*out=n*0x138+0x50;}else{cri_report_error_code(0,D_089520E0,-2);r=-2;}return r;}
extern s32 cri_binder_binding_count,cri_binder_bind_unbind_lock;
extern void cri_cs_enter(s32),cri_cs_leave(s32);
extern s32 cri_binder_release_subtree(Bind*,s32);
s32 cri_binder_unbind(s32 a){Bind*p=cri_binder_lookup_bind_id(a);s32 r;if(p){if(p->kind!=2){cri_cs_enter(cri_binder_bind_unbind_lock);{s32 n=cri_binder_release_subtree(p,a);cri_binder_binding_count-=n;}cri_cs_leave(cri_binder_bind_unbind_lock);r=0;}else{cri_report_error(0,D_0895221C);r=-1;}}else{cri_report_error(1,D_089521D8);r=-2;}return r;}