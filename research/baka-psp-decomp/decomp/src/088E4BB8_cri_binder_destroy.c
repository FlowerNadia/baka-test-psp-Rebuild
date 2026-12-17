typedef struct {s32 w[5];s32 value,kind;} Binder;
extern char D_08951D8C[],D_08951D98[];
extern s32 D_08AE6E28,cri_binder_binding_count,cri_binder_bind_unbind_lock;
extern s32 cri_binder_release_subtree(Binder*,s32);
extern void cri_cs_enter(s32);extern void cri_cs_leave(s32);
extern void cri_report_error(s32,char*,s32);extern void cri_report_error_code(Binder*,char*,s32);
s32 cri_binder_destroy(Binder *p){s32 n;if(!p){cri_report_error_code(p,D_08951D8C,-2);return -2;}if(p->kind!=2){cri_report_error(0,D_08951D98,-2);return -1;}cri_cs_enter(cri_binder_bind_unbind_lock);n=cri_binder_release_subtree(p,p->value);if(n>=2)cri_binder_binding_count=cri_binder_binding_count-n+1;D_08AE6E28--;cri_cs_leave(cri_binder_bind_unbind_lock);return 0;}