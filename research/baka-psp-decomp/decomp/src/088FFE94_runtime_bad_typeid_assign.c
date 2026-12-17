/* identical to runtime_bad_exception_assign (matched), with its names changed by decompdecomp */
typedef struct Frame {struct Frame*prev;u8 tag;u8 pad[3];void*data;void*object;u8 pad2[4];u16 state;u8 tail[0x5a];} Frame;
extern Frame*runtime_exception_frame_head;
extern void*runtime_exception_base_assign(void*,s32);
void*runtime_bad_typeid_assign(void*p,s32 b){Frame f;f.prev=runtime_exception_frame_head;runtime_exception_frame_head=&f;f.tag=2;f.data=0;runtime_exception_base_assign(p,b);runtime_exception_frame_head=f.prev;return p;}
typedef struct Pool {struct Pool*prev;char*buffer;u32 size;u32 used;s8 flag;char pad[7];} Pool;
typedef struct Block {struct Block*prev;s32 size;void*data;s8 flag;} Block;
extern Pool runtime_exception_static_pool;extern char runtime_exception_static_buffer[];extern Pool*runtime_exception_current_pool;extern Block*runtime_exception_top_block;
extern void runtime_exception_pool_reset(Pool*);
extern void*runtime_exception_heap_alloc(s32);
void runtime_exception_init_static_pool(void){Pool*p=&runtime_exception_static_pool;runtime_exception_pool_reset(p);*(char*volatile*)&p->buffer=runtime_exception_static_buffer;p->size=0x2000;p->used=0;p->flag=0;runtime_exception_current_pool=p;}
void*runtime_exception_push_block(s32 n,Block**out){u32 off=runtime_exception_current_pool->used;u32 next=off+16;char*data;Block*p;
*out=(Block*)(runtime_exception_current_pool->buffer+off);data=runtime_exception_current_pool->buffer+next;runtime_exception_current_pool->used=next+n;(*out)->prev=runtime_exception_top_block;(*out)->data=data;p=*out;runtime_exception_top_block=p;p->size=n;(*out)->flag=0;return data;}
void runtime_exception_grow_pool(u32 n){Block*b;Pool*p;void*buf;u32 size=((n>>13)*0x2000)+0x2000;if((u32)(size-n)<0x1000)size+=0x2000;p=runtime_exception_push_block(0x20,&b);b->flag=1;buf=runtime_exception_heap_alloc(size);{Pool*prev=runtime_exception_current_pool;runtime_exception_current_pool=p;p->prev=prev;}p->buffer=buf;p->size=size;p->used=0;p->flag=1;}