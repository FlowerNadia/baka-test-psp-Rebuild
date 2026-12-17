typedef struct {u32 u0;s32 valid;u32 u8;s32 used,remaining;u8*base;s32 capacity;void(*cb)(void*,s32);void*ctx;} Handle;
typedef struct {u8*data;s32 count;} Buf;
extern char D_0894C314[],D_0894C334[],D_0894C410[],D_0894C41C[];
extern s32 crw_strcpy_ignoring_capacity(char*,s32,const char*);extern s32 crw_strcat_ignoring_capacity(char*,s32,const char*);extern void sj_report_error(char*);
static inline void err(const char*id,const char*msg){char s[64];crw_strcpy_ignoring_capacity(s,64,id);crw_strcat_ignoring_capacity(s,64,msg);sj_report_error(s);}
static inline __attribute__((always_inline)) void consume(Handle*p,s32 mode,Buf*b){if(mode!=0){if(mode==1){s32 r=p->remaining-b->count;r=r<0?0:r;p->remaining=r;{s32 cap=p->capacity; s32 n=p->used+b->count;p->used=cap<n?cap:n;}if(p->remaining==b->data-p->base)return;}else{void(*cb)(void*,s32)=p->cb;b->count=0;b->data=0;if(cb)cb(p->ctx,-3);return;}}if(p->cb)p->cb(p->ctx,-3);}
void sjmem_unget_chunk_unlocked(Handle*p,s32 mode,Buf*b){if(!p){err(D_0894C41C,D_0894C334);return;}if(!p->valid){err(D_0894C410,D_0894C314);return;}if(b->count>0&&b->data)consume(p,mode,b);}