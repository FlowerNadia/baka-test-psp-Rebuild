typedef struct{u32 u0;s32 valid;u8 pad[20];void(*cb)(void*,s32);void*ctx;} Handle;
typedef struct{void*data;s32 count;} Buf;
extern char D_0894C314[],D_0894C334[],D_0894C3F8[],D_0894C404[];
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*);extern s32 crw_strcat_ignoring_capacity(char*,s32,const char*);extern void sj_report_error(char*);
static inline void err(const char*id,const char*msg){char s[64];crw_strcpy_ignoring_capacity(s,64,id);crw_strcat_ignoring_capacity(s,64,msg);sj_report_error(s);}
static inline void doit(Handle*p,s32 mode,Buf*b){if(mode!=1){b->count=0;b->data=0;if(p->cb)p->cb(p->ctx,-3);}}
static inline void checkmode(Handle*p,s32 mode,Buf*b){if(mode!=0)doit(p,mode,b);}
void sjmem_put_chunk_unlocked(Handle*p,s32 mode,Buf*b){if(!p){err(D_0894C404,D_0894C334);return;}if(!p->valid){err(D_0894C3F8,D_0894C314);return;}if(b->count>0&&b->data)checkmode(p,mode,b);}
