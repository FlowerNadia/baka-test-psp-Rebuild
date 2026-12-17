extern int psprna_service_depth,sjmem_refcount;extern char sjmem_handles[];
extern void memset(void*,int,int);
extern void sj_acquire_runtime_ref(void),sj_lock(void),sj_unlock(void),sj_release_runtime_ref(void);
void psprna_decrement_service_depth(void){psprna_service_depth--;}
void psprna_reset_service_depth(void){psprna_service_depth=0;}
void sjmem_init(void){sj_acquire_runtime_ref();sj_lock();if(!sjmem_refcount)memset(sjmem_handles,0,1152);sjmem_refcount++;sj_unlock();}
void sjmem_finish(void){sj_lock();if(--sjmem_refcount==0)memset(sjmem_handles,0,1152);sj_unlock();sj_release_runtime_ref();}
