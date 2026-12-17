extern s32 sjmem_refcount;extern char sjmem_handles[];extern void *memset(void*,s32,u32);
extern void sj_acquire_runtime_ref(void),sj_lock(void),sj_unlock(void);
extern void sjmem_put_chunk_unlocked(s32,s32,s32),sjmem_unget_chunk_unlocked(s32,s32,s32);
void sjmem_init(void){sj_acquire_runtime_ref();sj_lock();if(!sjmem_refcount)memset(sjmem_handles,0,1152);sjmem_refcount++;sj_unlock();}
void sjmem_put_chunk(s32 a,s32 b,s32 c){sj_lock();sjmem_put_chunk_unlocked(a,b,c);sj_unlock();}
void sjmem_unget_chunk(s32 a,s32 b,s32 c){sj_lock();sjmem_unget_chunk_unlocked(a,b,c);sj_unlock();}
s32 pspm_get_buffer_slot_data(s32*p){s32 r=0;if(p)r=p[1];return r;}