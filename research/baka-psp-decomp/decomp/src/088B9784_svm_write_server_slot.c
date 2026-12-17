typedef struct {s32 callback,arg;char*name;} Entry;
extern Entry D_08AE57D8[8][6];
typedef struct {void(*callback)(s32,char*);s32 arg;} Error;
extern Error D_08AE5A58;extern char D_08B21DB0[];
extern char D_0894C950[],D_0894C9B0[],D_0894C9D4[],D_0894C9FC[];
extern s32 crw_strncpy_ignoring_capacity(char*,s32,char*,s32);
static inline void report(char*s){if(!s){D_08AE5A58.callback(D_08AE5A58.arg,0);return;}crw_strncpy_ignoring_capacity(D_08B21DB0,256,s,255);if(!D_08AE5A58.callback)return;D_08AE5A58.callback(D_08AE5A58.arg,D_08B21DB0);}
void svm_write_server_slot(u32 type,u32 id,s32 callback,s32 arg,char*name){
Entry*p;
if(id>=6){report(D_0894C9B0);return;}
if(type>=8){report(D_0894C9D4);return;}
p=&D_08AE57D8[type][id];
if(p->callback)report(D_0894C9FC);
p->callback=callback;p->arg=arg;if(!name)name=D_0894C950;p->name=name;
}