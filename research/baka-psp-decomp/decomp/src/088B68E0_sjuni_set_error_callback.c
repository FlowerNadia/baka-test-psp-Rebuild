extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*),crw_strcat_ignoring_capacity(char*,s32,const char*);
extern char D_0894C6F4[],D_0894C714[],D_0894C748[],D_0894C754[];
typedef struct {s32 vtable;s8 valid;u8 pad[35];s32 a,b;} Handle;
static inline void report_error(const char*code,const char*msg){char buf[64];crw_strcpy_ignoring_capacity(buf,64,code);crw_strcat_ignoring_capacity(buf,64,msg);sj_report_error(buf);}
void sjuni_set_error_callback(Handle*p,s32 a,s32 b){sj_lock();if(!p)report_error(D_0894C748,D_0894C714);else if(!p->valid)report_error(D_0894C754,D_0894C6F4);else {p->a=a;p->b=b;}sj_unlock();}