extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
extern char D_0894C6DC[],D_0894C6E8[],D_0894C6F4[],D_0894C714[];
typedef struct {volatile s32 vtable;union {volatile s32 word;s8 byte; } valid;volatile s32 a,b,c,d,e,f,g,h,i,j;} Handle;
static inline void report_error(const char*code,const char*msg){char buf[64];crw_strcpy_ignoring_capacity(buf,64,code);crw_strcat_ignoring_capacity(buf,64,msg);sj_report_error(buf);}
void sjuni_destroy(Handle*p){sj_lock();if(!p)report_error(D_0894C6DC,D_0894C714);else if(!p->valid.byte)report_error(D_0894C6E8,D_0894C6F4);else {p->valid.word=0;p->vtable=0;p->a=0;p->b=0;*(volatile s8*)&p->valid.byte=0;p->c=0;p->d=0;p->e=0;p->f=0;p->g=0;p->h=0;p->i=0;p->j=0;}sj_unlock();}