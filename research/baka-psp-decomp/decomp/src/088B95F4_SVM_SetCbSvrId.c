typedef struct{s32 cb;void*arg;char*name;}Server;
extern Server D_08AE57D8[8][6];extern char D_0894C950[],D_0894C958[],D_0894C988[],D_08B21DB0[];
extern struct{void(*cb)(void*,char*);void*arg;}D_08AE5A58;
extern char*crw_strncpy_ignoring_capacity(char*,s32,char*,s32);
static inline void report(char*s){if(!s){D_08AE5A58.cb(D_08AE5A58.arg,0);return;}crw_strncpy_ignoring_capacity(D_08B21DB0,256,s,255);if(!D_08AE5A58.cb)return;D_08AE5A58.cb(D_08AE5A58.arg,D_08B21DB0);}
s32 SVM_SetCbSvrId(u32 type,s32 cb,void*arg,char*name){s32 i;if(type>=8){report(D_0894C988);return -1;}for(i=0;i<6;i++){Server*p=&D_08AE57D8[type][i];if(p->cb!=0)continue;p->cb=cb;p->arg=arg;if(name)p->name=name;else p->name=D_0894C950;break;}if(i==6){report(D_0894C958);return -1;}return i;}