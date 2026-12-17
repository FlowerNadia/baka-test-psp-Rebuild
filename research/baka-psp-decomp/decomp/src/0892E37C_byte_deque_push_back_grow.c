extern s32 libc_move_overlapping_bytes(s32,s32,s32);
extern s32 range_copy_zero_tag(void);
typedef struct { s32 x[4]; u8 *cur,*start,*end; u8 **node,**map; u32 cap; } Deque;
extern void deque_reallocate_map(Deque*,s32,s32);
extern void *(*game_heap_api[])(s32,s32);
s8 return_s8_zero_92e434(void) { s32 v=0; return (s8)v; }
s32 copy_range_return_end(s32 a,s32 b,s32 c) { s32 n; if(b==a) { n=c; } else { n=b-a; n=libc_move_overlapping_bytes(c,a,n)+n; } return n; }
s32 copy_range_return_end_tagged(s32 a,s32 b,s32 c) { struct { s8 x,y; s32 v; } t; s32 n; ((volatile s8*)&t)[1]=0; ((volatile s32*)&t)[1]=range_copy_zero_tag(); if(b==a) { n=c; } else { n=b-a; n=libc_move_overlapping_bytes(c,a,n)+n; } return n; }
void byte_deque_push_back_grow(Deque *p,u8 *q) { u8 v=*q; if(p->cap-((s32)((u8*)p->node-(u8*)p->map)/4)<2U) deque_reallocate_map(p,1,0); p->node[1]=game_heap_api[1](128,1); { u8 *dest=p->cur; if(dest) *dest=v; } { u8 **next=p->node+1; u8 *block=*next; p->node=next; p->start=block; } { u8 *end=p->start+128; u8 *cur=((volatile Deque*)p)->start; p->end=end; p->cur=cur; } }