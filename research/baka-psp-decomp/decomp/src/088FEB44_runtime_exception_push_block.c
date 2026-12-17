typedef struct Pool {struct Pool*prev;char*buffer;u32 size;u32 used;s8 flag;char pad[7];} Pool;
typedef struct Block {struct Block*prev;s32 size;void*data;s8 flag;} Block;
extern Pool*runtime_exception_current_pool;extern Block*runtime_exception_top_block;
void*runtime_exception_push_block(s32 n,Block**out){u32 off=runtime_exception_current_pool->used;u32 next=off+16;char*data;Block*p;
*out=(Block*)(runtime_exception_current_pool->buffer+off);data=runtime_exception_current_pool->buffer+next;runtime_exception_current_pool->used=next+n;(*out)->prev=runtime_exception_top_block;(*out)->data=data;p=*out;runtime_exception_top_block=p;p->size=n;(*out)->flag=0;return data;}