extern char D_0894C4B4[],D_0894C4D4[],D_0894C540[],D_0894C54C[];
extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
extern void memset(void*,s32,s32);
typedef struct {s32 vt,valid;} Handle;
static inline void report_error(const char*code,const char*msg){char buf[64];crw_strcpy_ignoring_capacity(buf,64,code);crw_strcat_ignoring_capacity(buf,64,msg);sj_report_error(buf);}
void sjrbf_destroy(Handle*p){sj_lock();if(!p)report_error(D_0894C540,D_0894C4D4);else if(!p->valid)report_error(D_0894C54C,D_0894C4B4);else {memset(p,0,72);p->valid=0;}sj_unlock();}