typedef struct Pool {struct Pool*prev;char*buffer;u32 size;u32 used;s8 flag;char pad[7];} Pool;
typedef struct Block {struct Block*prev;s32 size;void*data;s8 flag;} Block;
extern Pool*runtime_exception_current_pool;
extern void*runtime_exception_heap_alloc(s32);
extern void*runtime_exception_push_block(s32,Block**);
static inline u32 round3(u32 n){u32 s=(n>>13)*0x2000+0x2000;do{if((u32)(s-n)>=0x1000)break;return s+0x2000;}while(0);return s;}
static inline Pool* mark(Pool*p,Block*b){b->flag=1;return p;}
void runtime_exception_grow_pool(u32 n){Block*b;Pool*p;void*buf;u32 input=n;u32 value=input;u32 s=(value>>13)*0x2000+0x2000;if((u32)(s-value)<0x1000) {
 s+=0x2000;
}
u32 size=s;p=runtime_exception_push_block(0x20,&b);p=mark(p,b);buf=runtime_exception_heap_alloc(size);{Pool*prev=runtime_exception_current_pool;runtime_exception_current_pool=p;p->prev=prev;}p->buffer=buf;p->size=size;p->used=0;p->flag=1;}