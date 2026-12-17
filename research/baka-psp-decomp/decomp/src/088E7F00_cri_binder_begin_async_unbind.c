extern void *cri_binder_lookup_bind_id(s32);
extern void cri_binder_set_forest_status(void*,s32),cri_binder_visit_forest(void*,void(*)(void)),cri_binder_step_close(void);
extern void cri_cs_enter(s32),cri_cs_leave(s32),cri_report_error(s32,char*);
extern char D_089521D8[],D_0895221C[];extern s32 cri_binder_bind_unbind_lock;
s32 cri_binder_begin_async_unbind(s32 id){s32 r;void*p=cri_binder_lookup_bind_id(id);if(p){if(*(s32*)((char*)p+24)!=2){cri_cs_enter(cri_binder_bind_unbind_lock);cri_binder_set_forest_status(p,3);cri_binder_visit_forest(p,cri_binder_step_close);cri_cs_leave(cri_binder_bind_unbind_lock);r=0;}else{cri_report_error(0,D_0895221C);r=-1;}}else{cri_report_error(1,D_089521D8);r=-2;}return r;}