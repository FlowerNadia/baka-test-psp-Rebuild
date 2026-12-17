typedef struct CB {s32 pad;void(*cb)(s32);s32 ctx; s32 padc[3];s32 started,done;} CB;
extern u32 cri_thread_read_fcsr(void);
extern void cri_thread_exchange_fcsr(u32);
s32 cri_thread_entry(s32 unused,CB **p){CB *s=*p;union {u32 v;struct{u32 low:7,clear:5,high:20;} b;}x;x.v=cri_thread_read_fcsr();x.b.clear=0;cri_thread_exchange_fcsr(x.v);s->started=1;if(s->cb)s->cb(s->ctx);s->done=1;return 0;}
typedef struct Block{struct Block * volatile next;void *data;u32 limit; s32 used;u8 owned;} Block;
extern Block *runtime_exception_current_pool;
extern void runtime_exception_init_static_pool(void),runtime_exception_grow_pool(s32),runtime_exception_pop_block(void*),runtime_exception_heap_free(void*);
extern void *runtime_exception_push_block(s32,s32*);
void *runtime_exception_stack_alloc(s32 n){s32 out; s32 rem=n&15; s32 padding;if(!runtime_exception_current_pool)runtime_exception_init_static_pool();padding=0;if(rem)padding=16-rem;n+=padding;if(runtime_exception_current_pool->limit<(u32)(n+runtime_exception_current_pool->used+64))runtime_exception_grow_pool(n);return runtime_exception_push_block(n,&out);}
void runtime_exception_stack_free(void *a){Block *p;runtime_exception_pop_block(a);p=runtime_exception_current_pool;if(p->used==0&&p->next){Block *next=p->next;u8 owned=p->owned;runtime_exception_current_pool=next;if(owned)runtime_exception_heap_free(p->data);runtime_exception_pop_block(p);}}
typedef struct Node {struct Node *next;u8 kind;u8 pad[3];s32 handle;} Node;
extern Node *runtime_exception_frame_head;
extern s32 runtime_exception_match_handler(s32,s32,s32,s32,s32,s32,s32,s32*);
s32 runtime_exception_spec_allows(s32 a,s32 b,s32 c){s32 out;Node*p=runtime_exception_frame_head;s32 r=0;for(;p;p=p->next){if(p->kind==2)break;}if(p->handle&&runtime_exception_match_handler(p->handle,a,b&255,c,0,0,0,&out))r=1;return r;}
