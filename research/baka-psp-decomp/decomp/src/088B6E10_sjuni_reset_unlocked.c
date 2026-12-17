typedef struct Node {struct Node*next;s32 a;void*b;s32 c;} Node;
typedef struct {void*x;s8 valid;u8 pad[3];s32 unknown;Node*nodes;s32 count;Node*free; s32 a,b,c,d;} Pool;
extern void crw_strcpy_ignoring_capacity(char*,s32,char*),crw_strcat_ignoring_capacity(char*,s32,char*),sj_report_error(char*);
extern char D_0894C6F4[],D_0894C714[],D_0894C7A8[],D_0894C7B4[];
static inline void pool_error(char*code,char*text){char msg[64];crw_strcpy_ignoring_capacity(msg,64,code);crw_strcat_ignoring_capacity(msg,64,text);sj_report_error(msg);}
void sjuni_reset_unlocked(Pool*p){s32 i;Node*n;
if(!p){pool_error(D_0894C7B4,D_0894C714);return;}
if(!p->valid){pool_error(D_0894C7A8,D_0894C6F4);return;}
i=0;n=p->nodes;p->free=n;for(;i<p->count-1;i++){n[i].c=0;n[i].b=0;n[i].next=&n[i+1];}
{volatile Node*q=(volatile Node*)((u32)(i<<4)+(u32)n);volatile Pool*t=p;q->next=0;q->c=0;t->d=0;q->b=0;t->a=0;t->b=0;t->c=0;}}