extern void sj_lock(void),sj_unlock(void),sj_report_error(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*);
extern char D_0894C4B4[],D_0894C4D4[],D_0894C5A0[],D_0894C5AC[];
typedef struct {void*vtable;s32 valid;u32 unk8;void*a;void*b;u8 pad[36];void(*error)(void*,s32);void*ctx;} Handle7;
static inline void report_error(char*b,char*id,char*message){crw_strcpy_ignoring_capacity(b,64,id);crw_strcat_ignoring_capacity(b,64,message);sj_report_error(b);}
void*sjrbf_get_available_bytes(Handle7*p,s32 selector){void*r;char a[64],b[64];sj_lock();if(!p){report_error(a,D_0894C5A0,D_0894C4D4);r=0;}else if(!p->valid){report_error(b,D_0894C5AC,D_0894C4B4);r=0;}else if(selector==1)r=p->a;else if(selector==0)r=p->b;else{if(p->error)p->error(p->ctx,-3);r=0;}sj_unlock();return r;}