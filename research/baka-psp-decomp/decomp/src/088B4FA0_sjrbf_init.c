extern void sj_acquire_runtime_ref(void),sj_lock(void),sj_unlock(void),sj_release_runtime_ref(void);
extern void*memset(void*,s32,u32);
extern s32 sjrbf_refcount,D_08AE57B4;
extern char*volatile D_08AE57B0;
extern char D_0894C440[],sjrbf_handles[],D_08B211B0[],D_0894C4D4[],D_0894C534[];
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*),sj_report_error(char*);
void sjrbf_finish(void){sj_lock();if(--sjrbf_refcount==0)memset(sjrbf_handles,0,0x4800);sj_unlock();sj_release_runtime_ref();}
void sjrbf_init(void){D_08AE57B0=D_0894C440;sj_acquire_runtime_ref();sj_lock();if(!sjrbf_refcount)memset(sjrbf_handles,0,0x4800);sjrbf_refcount++;sj_unlock();}
void sjuni_init(void){sj_acquire_runtime_ref();sj_lock();if(!D_08AE57B4)memset(D_08B211B0,0,0xC00);D_08AE57B4++;sj_unlock();}
void sjrbf_set_buffer(s32*p,s32 b,s32 c,s32 d){struct{char buf[64];}v;sj_lock();if((p==0)|(b==0)){crw_strcpy_ignoring_capacity(v.buf,64,D_0894C534);crw_strcat_ignoring_capacity(v.buf,64,D_0894C4D4);sj_report_error(v.buf);}else{p[7]=b;p[8]=c;p[9]=d;}sj_unlock();}