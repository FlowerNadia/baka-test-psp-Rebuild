static inline u8*place(s32 n,u8*p){return p;}
typedef struct{u8*cur,*start,*end;u8**node;s32 pad[4];u8**map;} FDeque;
extern void deque_reallocate_map(FDeque*,s32,s32);extern void*(*game_heap_api[])(s32,s32);
void byte_deque_push_front_grow(FDeque*p,u8*q){u8 v=*q;if((u32)((s32)((u8*)p->node-(u8*)p->map)/4)<1U)deque_reallocate_map(p,1,1);p->node[-1]=game_heap_api[1](128,1);{u8**n=p->node-1;u8*b=*n;p->node=n;u8*e=b+128;p->start=b;p->end=e;u8*d=p->end-1;p->cur=d;{u8*d2=place(1,d);if(d2)*d2=v;}}}