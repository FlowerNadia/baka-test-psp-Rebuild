typedef struct {u32 u0;s32 valid;u32 u8;s32 remaining; s32 offset;u8 *base;u32 u18;void(*cb)(void*,s32);void*ctx;} Handle;
typedef struct {void*data;s32 count;} Buf;
extern char D_0894C314[],D_0894C334[],D_0894C3E0[],D_0894C3EC[];
s32 crw_strcpy_ignoring_capacity(char*,s32,const char*);s32 crw_strcat_ignoring_capacity(char*,s32,const char*);void sj_report_error(char*);
static inline void err(const char*id,const char*msg){char s[64];crw_strcpy_ignoring_capacity(s,64,id);crw_strcat_ignoring_capacity(s,64,msg);sj_report_error(s);}
void sjmem_get_chunk_unlocked(Handle*p,s32 mode,s32 n,Buf*b) {
 if(!p){err(D_0894C3EC,D_0894C334);return;}
 if(!p->valid){err(D_0894C3E0,D_0894C314);return;}
 if(mode==0){b->count=0;b->data=0;return;}
 if(mode==1){s32 k=p->remaining<n?p->remaining:n;b->count=k;b->data=p->base+p->offset;p->offset+=k;p->remaining-=b->count;return;}
 b->count=0;b->data=0;if(p->cb)p->cb(p->ctx,-3);
}