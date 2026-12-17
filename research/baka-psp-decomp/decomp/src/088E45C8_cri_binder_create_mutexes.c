extern s32 cri_binder_critical_section,cri_binder_release_queue_lock,cri_binder_bind_unbind_lock,D_08AE6E3C;
extern char D_08AE70B0[],D_08AE70F8[],D_08AE7140[],D_08AE7188[];
extern s32 cri_cs_create_lwmutex(void*,s32);
extern void cri_binder_destroy_mutexes(void);
s32 cri_binder_create_mutexes(void){s32 r,t;
cri_binder_critical_section=cri_cs_create_lwmutex(D_08AE70B0,72);
cri_binder_release_queue_lock=cri_cs_create_lwmutex(D_08AE70F8,72);
cri_binder_bind_unbind_lock=cri_cs_create_lwmutex(D_08AE7140,72);
t=cri_cs_create_lwmutex(D_08AE7188,72);D_08AE6E3C=t;
if(!cri_binder_critical_section || !cri_binder_release_queue_lock || !cri_binder_bind_unbind_lock || (r=0,!t)){cri_binder_destroy_mutexes();r=-1;}return r;}