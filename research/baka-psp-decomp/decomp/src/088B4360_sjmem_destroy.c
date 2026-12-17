extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
extern char D_0894C2FC[],D_0894C308[],D_0894C314[],D_0894C334[];
typedef struct {volatile s32 vtable,valid,a,b,c,d,e,f,g;} Handle;
static inline void report_error(const char*code,const char*msg){char buf[64];crw_strcpy_ignoring_capacity(buf,64,code);crw_strcat_ignoring_capacity(buf,64,msg);sj_report_error(buf);}
void sjmem_destroy(Handle*p){sj_lock();if(!p)report_error(D_0894C2FC,D_0894C334);else if(!p->valid)report_error(D_0894C308,D_0894C314);else {p->valid=0;p->vtable=0;p->a=0;p->b=0;p->c=0;p->d=0;p->e=0;p->f=0;p->g=0;}sj_unlock();}