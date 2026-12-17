typedef struct {void *data;s32 count;} Buf;
typedef struct Node {void *next;s32 unk;Buf buf;} Node;
typedef struct {s32 unk;s8 valid,merge;u8 pad[14];void *free;void *list[4];void(*cb)(void*,s32);void *ctx;} Handle;
extern char D_0894C6F4[],D_0894C714[],D_0894C7D8[],D_0894C7E4[];
s32 crw_strcpy_ignoring_capacity(char*,s32,const char*);s32 crw_strcat_ignoring_capacity(char*,s32,const char*);void sj_report_error(char*);
static inline void err(const char*id,const char*msg){char s[64];crw_strcpy_ignoring_capacity(s,64,id);crw_strcat_ignoring_capacity(s,64,msg);sj_report_error(s);}
static inline __attribute__((always_inline)) void unpack(volatile Buf*b,void **data,s32*count){*count=b->count;if(*count>0)*data=b->data;}
void sjuni_put_chunk_unlocked(Handle*p,u32 mode,volatile Buf*b){
 s32 count;void *data;Node *n;void *volatile *tail;
 if(!p){err(D_0894C7E4,D_0894C714);return;}
 if(!p->valid){err(D_0894C7D8,D_0894C6F4);return;}
 if(mode<4){
  unpack(b,&data,&count);if(count<=0)return;if(!data)return;
  n=0;tail=&p->list[mode];
  if(*tail){do{n=*tail;tail=(void *volatile *)n;}while(*tail);}
  if(p->merge==1 && n && (u8*)n->buf.data+n->buf.count==data){n->buf.count+=count;return;}
  n=p->free;
  if(n){*(void *volatile*)&n->buf.data=b->data;p->free=n->next;n->buf.count=b->count;n->next=0;*tail=n;return;}
 }
 if(p->cb)p->cb(p->ctx,-3);
}