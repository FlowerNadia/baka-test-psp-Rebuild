typedef struct Dev2 {s32 v[11]; s32 lock;} Dev2;
extern s32 cri_binder_visit_forest(Dev2*,void (*)(void));
extern void cri_binder_step_close(void),cri_binder_unbind(s32);
extern s32 cri_atomic_exchange_s32(void *,s32);
extern void cri_binder_step_binding(Dev2*,Dev2*);
extern Dev2 *cri_binder_lookup_bind_id(s32);
extern s32 cri_binder_release_queued_node(Dev2*);
extern void cri_binder_queue_release_tree(s32,s32),cri_binder_queue_release(Dev2*,s32);
extern s32 cri_binder_collect_detached_dependents(s32,s32);
extern Dev2 *D_08AE6E0C;
void cri_binder_finish_unbind_if_ready(s32 a,Dev2 *b){if(cri_binder_visit_forest(b,cri_binder_step_close)>0){}else cri_binder_unbind(a);}
void cri_binder_service_node(s32 a,Dev2 *b){s32 *p=&b->lock; s32 t;
if(cri_atomic_exchange_s32(p,1)==0){t=b->v[8];if(t!=3){if(t!=2)cri_binder_step_binding(b,b);}else cri_binder_finish_unbind_if_ready(a,b);cri_atomic_exchange_s32(p,0);}}
s32 cri_binder_get_bind_status(s32 a,s32 *out){Dev2 *p; s32 r=-2,t;p=cri_binder_lookup_bind_id(a);if(p){cri_binder_service_node(a,p);r=-2;if(out){p=cri_binder_lookup_bind_id(a);if(p==0)t=4;else t=p->v[8];*out=t;r=0;}}else if(out)*out=a?4:6;return r;}
s32 cri_binder_stage_unbind(Dev2 *a,s32 b){s32 r=0;if(cri_binder_release_queued_node(a)==0){if(a->v[6]){cri_binder_queue_release_tree(a->v[2],b);cri_binder_queue_release(a,b);do{}while(cri_binder_collect_detached_dependents(D_08AE6E0C->v[2],0));r=1;}}return r;}