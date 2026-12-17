void cri_binder_clear_file_info(volatile s32*p) {p[7]=0;p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;}
extern s32 cri_binder_critical_section,cri_binder_release_queue_lock,cri_binder_bind_unbind_lock,D_08AE6E3C;
extern void cri_cs_destroy_lwmutex(s32);
void cri_binder_destroy_mutexes(void) {
if(cri_binder_critical_section){cri_cs_destroy_lwmutex(cri_binder_critical_section);cri_binder_critical_section=0;}
if(cri_binder_release_queue_lock){cri_cs_destroy_lwmutex(cri_binder_release_queue_lock);cri_binder_release_queue_lock=0;}
if(cri_binder_bind_unbind_lock){cri_cs_destroy_lwmutex(cri_binder_bind_unbind_lock);cri_binder_bind_unbind_lock=0;}
if(D_08AE6E3C){cri_cs_destroy_lwmutex(D_08AE6E3C);D_08AE6E3C=0;}
}
s32 cri_binder_calc_pool_work_size(s32 a,s32 b){s32 r=0;if(a)r=(a<<6)+b*a+(a<<3)+96;return r;}
typedef struct Node4450 {s32 x;struct Node4450 *next,*child;} Node4450;
s32 cri_binder_visit_forest(Node4450*p,s32 (*cb)(void*)) {s32 sum=0;while(p){s32 n;if(p->child)cri_binder_visit_forest(p->child,cb);n=cb(p);p=p->next;sum+=n;}return sum;}