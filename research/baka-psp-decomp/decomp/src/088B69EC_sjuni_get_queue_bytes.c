void sj_lock(void),sj_unlock(void),sj_report_error(char*);void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*);extern char D_0894C6F4[],D_0894C714[],D_0894C760[],D_0894C76C[];
typedef struct Node{struct Node*next;u32 pad[2];s32 size;}Node;
typedef struct{u32 vt;s8 valid;u8 pad[19];Node*lists[4];void(*cb)(s32,s32);s32 ctx;}Obj;
static inline void report_error(char*b,char*id,char*message){crw_strcpy_ignoring_capacity(b,64,id);crw_strcat_ignoring_capacity(b,64,message);sj_report_error(b);}
static inline Node*lookup(Obj*p,u32 offset){return *(Node**)((u8*)p+offset+0x18);}
static inline s32 sum(Node*n){s32 r=0;while(n){r+=n->size;n=n->next;}return r;}
s32 sjuni_get_queue_bytes(Obj*p,u32 mode){s32 r;char a[64],b[64];sj_lock();if(!p){report_error(a,D_0894C760,D_0894C714);r=0;}else if(!p->valid){report_error(b,D_0894C76C,D_0894C6F4);r=0;}else if(mode>=4){if(p->cb)p->cb(p->ctx,-3);r=0;}else{r=sum(lookup(p,mode*4));}sj_unlock();return r;}