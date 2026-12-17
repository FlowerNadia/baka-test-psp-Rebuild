extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*);
extern char D_0894C314[],D_0894C334[],D_0894C368[],D_0894C374[];
typedef struct {s32 vt,valid,pad[5],a,b;} H;
static inline void error(char*id,char*msg){char b[64];crw_strcpy_ignoring_capacity(b,64,id);crw_strcat_ignoring_capacity(b,64,msg);sj_report_error(b);}
void sjmem_set_error_callback(H*p,s32 a,s32 b){sj_lock();if(!p){error(D_0894C368,D_0894C334);}else{if(!p->valid)error(D_0894C374,D_0894C314);else{p->a=a;p->b=b;}}sj_unlock();}