typedef struct Node {struct Node*next;s32 count;s32 cb[32];} Node;
typedef struct State{u8 pad[0x148];Node *head;Node first;}State;
extern State *libc_default_reent;extern void *libc_malloc(u32);
static inline State *initial_root(void){return libc_default_reent;}
s32 libc_atexit(s32 cb){volatile s32 saved;State *root=initial_root();Node*p=root->head;s32*count;if(!p){p=&root->first;root->head=p;}if(p->count>=32){saved=cb;p=libc_malloc(136);cb=saved;if(!p)return -1;p->count=0;root=(State *)*(u32 *)&libc_default_reent;p->next=root->head;libc_default_reent->head=p;}count=&p->count;{s32 i=*count;u32 offset=i*4;*count=i+1;*(s32*)((char*)p+offset+8)=cb;}return 0;}