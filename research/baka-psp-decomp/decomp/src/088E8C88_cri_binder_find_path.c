#define W(p,n) (*(s32*)((u8*)(p)+(n)))
#define P(p,n) (*(void**)((u8*)(p)+(n)))
extern s32 cri_binder_check_initialized(void); extern void cri_binder_clear_file_info(void*);
extern s32 cri_binder_lookup_path_internal(s32,s32,s32,void*,s32,s32*);
extern s32 cri_binder_lookup_in_node(void*,void*); extern s32 cri_binder_search_forest(void*,void*);
extern void cri_binder_has_checked_source_by_id(s32,void*); extern void*cri_binder_lookup_bind_id(s32);
void cri_binder_apply_alternate_source(void*a,void*b) { s32 t=W(a,0); if(t) {W(b,0)=t;W(b,24)=W(a,4);*(s64*)((u8*)b+8)=*(s64*)((u8*)a+8);W(b,28)=W(a,16);} }
s32 cri_binder_find_path(s32 a,s32 b,void*c,s32*d) {s32 r;if(d)*d=0;if(c)cri_binder_clear_file_info(c);r=-1;if(__builtin_expect(!cri_binder_check_initialized(),1))r=cri_binder_lookup_path_internal(a,b,0,c,0,d);return r;}
s32 cri_binder_search_subtree(void*a,void*b){s32 r=cri_binder_lookup_in_node(a,b);if(!r)r=cri_binder_search_forest(P(a,8),b);return r;}
s32 cri_binder_adjust_nested_cpk_result(void*a,void*b){s32 r=1;void*t;void*p;s32 v[4];if(W(a,28)==2){t=P(a,60);if(W(t,476)&2){cri_binder_has_checked_source_by_id(W(t,28),v);r=0;if(v[0]==0){W(b,16)=0;W(b,36)=0;}if(P(b,0)){p=cri_binder_lookup_bind_id(W(t,28));r=0;if(p){p=P(p,60);W(P(b,0),0)=W(p,0);W(P(b,0),24)=W(p,24);}}}}return r;}