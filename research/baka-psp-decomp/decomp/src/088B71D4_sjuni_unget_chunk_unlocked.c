typedef struct {u8*data;s32 count;} Buf;
typedef struct Node {struct Node*next;u32 pad;Buf b;} Node;
typedef struct {u8 pad[12];Node*free;Node*head[4];} Queue;
typedef struct {u8 pad[4];s8 valid,merge;u8 pad2[2];Queue q;void(*cb)(void*,s32);void*ctx;} Handle;
extern char D_0894C6F4[],D_0894C714[],D_0894C7F0[],D_0894C7FC[];
s32 crw_strcpy_ignoring_capacity(char*,s32,const char*);s32 crw_strcat_ignoring_capacity(char*,s32,const char*);void sj_report_error(char*);
static inline void err(const char*id,const char*msg){char s[64];crw_strcpy_ignoring_capacity(s,64,id);crw_strcat_ignoring_capacity(s,64,msg);sj_report_error(s);}
static inline void init(Node*n,Buf*b){n->b=*b;n->next=0;}
void sjuni_unget_chunk_unlocked(Handle*p,u32 mode,Buf*b){
 Node*n;u8*q;
 if(!p){err(D_0894C7FC,D_0894C714);return;}
 if(!p->valid){err(D_0894C7F0,D_0894C6F4);return;}
 if(mode<4){
 if(b->count<=0||!b->data)return;
 q=(u8*)p+8;
 n=((Node**)(q+16))[mode];
 if((p->merge==1)&(n!=0)){
 if(b->data+b->count==n->b.data){n->b.data=b->data;n->b.count+=b->count;return;}
 }
 n=p->q.free;
 if(n){p->q.free=n->next;init(n,b);n->next=((Node**)(q+16))[mode];((Node**)(q+16))[mode]=n;return;}
 }
 if(p->cb)p->cb(p->ctx,-3);
}