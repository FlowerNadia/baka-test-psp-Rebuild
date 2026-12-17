extern void byte_deque_alloc_blocks(void*,s32*,s32*);
extern struct {s32 x; s32(*alloc)(u32,s32);} game_heap_api;
void byte_deque_init_map(void*a,u32 n){
u32 nodes=(n>>7)+1,min=8,need=nodes+2;
s32 *p,*q,*end; s32 mem; u32 count;
count=*(min<need?&need:&min);(*(s32*)((u8*)a+36))=count;
mem=count?game_heap_api.alloc(count*4,1):0;
(*(s32*)((u8*)a+32))=mem;
p=(s32*)(mem+(((u32)((*(s32*)((u8*)a+36))-nodes)>>1)*4));q=p+nodes;
byte_deque_alloc_blocks(a,p,q);
{ s32 v=*p;(*(s32*)((u8*)a+12))=(s32)p;(*(s32*)((u8*)a+4))=v;(*(s32*)((u8*)a+8))=v+128;}
end=q-1;{s32 v=*end;(*(s32*)((u8*)a+28))=(s32)end;(*(s32*)((u8*)a+20))=v;(*(s32*)((u8*)a+24))=v+128;}
(*(s32*)((u8*)a+0))=(*(s32*)((u8*)a+4));(*(s32*)((u8*)a+16))=(*(s32*)((u8*)a+20))+(n&127);
}