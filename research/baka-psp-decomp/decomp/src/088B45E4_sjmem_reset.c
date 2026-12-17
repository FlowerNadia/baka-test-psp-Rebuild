extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
extern char D_0894C314[],D_0894C334[],D_0894C380[],D_0894C38C[];
typedef struct {s32 vtable,valid,pad,cur,pos,res,total;} Handle;
static inline void report_error(const char*code,const char*msg){char buf[64];crw_strcpy_ignoring_capacity(buf,64,code);crw_strcat_ignoring_capacity(buf,64,msg);sj_report_error(buf);}
void sjmem_reset(Handle*p){sj_lock();if(!p)report_error(D_0894C380,D_0894C334);else if(!p->valid)report_error(D_0894C38C,D_0894C314);else {p->cur=p->total;p->pos=0;}sj_unlock();}