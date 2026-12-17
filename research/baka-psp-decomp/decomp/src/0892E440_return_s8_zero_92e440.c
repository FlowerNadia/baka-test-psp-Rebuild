/* identical to return_s8_zero_92e434 (matched), with its names changed by decompdecomp */
extern void *libc_move_overlapping_bytes(void*,const void*,u32);
extern s32 range_copy_zero_tag(void);
s32 return_s8_zero_92e440(void){struct {s32 a:8;} t;t.a=0;return t.a;}
u8*copy_range_return_end_two_tags(u8*a,u8*b,u8*c){struct {s8 x,y,pad[2],z;s32 v;}t;s32 n;u8*r;t.y=0;t.z=0;t.v=range_copy_zero_tag();if(b==a)r=c;else{n=b-a;r=(u8*)libc_move_overlapping_bytes(c,a,n)+n;}return r;}
typedef struct {s32 x[4];u8*cur,*start,*end;u8**node,**map;u32 cap;} Deque;
extern void deque_reallocate_map(Deque*,s32,s32);
void byte_deque_reserve_map_back(Deque*p,s32 n){s32 d=(s32)((u8*)p->node-(u8*)p->map);u32 c=p->cap; if(c-d/4<(u32)(n+1))deque_reallocate_map(p,n,0);}
u8*copy_range_backward(u8*a,u8*b,u8*c){s32 n=b-a;if(n>0)return libc_move_overlapping_bytes(c-n,a,n);return c;}