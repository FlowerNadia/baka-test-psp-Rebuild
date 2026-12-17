typedef struct {s32 (*fn)(s32);s32 arg,unused;} ServerEntry;
typedef struct {void (*fn)(s32,char*);s32 arg;} LogCB;
extern ServerEntry D_08AE57D8[8][6];extern LogCB D_08AE5A58;
extern char D_08B21DB0[],D_0894C8FC[],D_0894C924[];
extern s32 crw_strncpy_ignoring_capacity(char*,s32,const char*,s32);
static inline void log_error(const char*a){if(!a){D_08AE5A58.fn(D_08AE5A58.arg,0);return;} {crw_strncpy_ignoring_capacity(D_08B21DB0,256,a,255);if(!D_08AE5A58.fn)return;D_08AE5A58.fn(D_08AE5A58.arg,D_08B21DB0);}}
s32 SVM_ExecSvrFuncId(u32 type,u32 id){s32 result=0;if(id>=6)log_error(D_0894C8FC);else if(type>=8)log_error(D_0894C924);else {ServerEntry*p=&D_08AE57D8[type][id];if(p->fn)result=p->fn(p->arg);}return result;}