typedef struct Buf {s32 data;s32 count;} Buf;
typedef struct Node {struct Node *next;s32 pad;s32 data;s32 count;} Node;
typedef struct Handle {s32 pad;s8 valid,mode;u8 pad6[14];Node *free;Node *heads[4];void (*error)(void*,s32);void *ctx;} Handle;
extern void sj_split_chunk(Buf*,s32,Buf*,Buf*);
extern char *crw_strcpy_ignoring_capacity(char*,s32,char*);extern char *crw_strcat_ignoring_capacity(char*,s32,char*);extern void sj_report_error(char*);
extern char D_0894C6F4[],D_0894C714[],D_0894C7C0[],D_0894C7CC[];
static inline void report_error(char *code,char *desc){char msg[64];crw_strcpy_ignoring_capacity(msg,64,code);crw_strcat_ignoring_capacity(msg,64,desc);sj_report_error(msg);}
void sjuni_get_chunk_unlocked(Handle *h,u32 i,s32 n,Buf *out){Buf b,rest;Node *p;Node **slot;u32 queuebase;
if(!h){report_error(D_0894C7CC,D_0894C714);return;}
if(!h->valid){report_error(D_0894C7C0,D_0894C6F4);return;}
if(i>=4){if(h->error)h->error(h->ctx,-3);out->data=0;out->count=0;return;}
{struct Q{s32 pad[4];Node *head;};queuebase=(u32)h+8;i=i*4+queuebase;slot=&((struct Q*)i)->head;}
p=*slot;if(!p)goto clear;
b.data=p->data;b.count=p->count;
if(n>=b.count){Node *next=p->next,*free=h->free;out->data=b.data;*slot=next;out->count=b.count;p->next=free;h->free=p;return;}
if(h->mode!=1)goto clear;
sj_split_chunk(&b,n,&b,&rest);*out=b;p->data=rest.data;p->count=rest.count;return;
clear:out->data=0;out->count=0;}