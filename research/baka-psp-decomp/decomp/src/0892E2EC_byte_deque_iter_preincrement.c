extern void*libc_move_overlapping_bytes(void*,const void*,u32);
extern s32 range_copy_zero_tag(void);
u8*copy_range_return_end_two_tags(u8*a,u8*b,u8*c){volatile struct{s8 x,y;}t;volatile struct{s8 z;s32 v;}u;s32 n;u8*r;t.y=0;u.z=0;u.v=range_copy_zero_tag();if(b==a)r=c;else{n=b-a;r=(u8*)libc_move_overlapping_bytes(c,a,n)+n;}return r;}
u8*copy_range_backward_tagged(u8*a,u8*b,u8*c){volatile struct{s8 x,y;s32 v;}t;s32 n;u8*r;t.y=0;t.v=range_copy_zero_tag();n=b-a;if(n>0)r=libc_move_overlapping_bytes(c-n,a,n);else r=c;return r;}
u8*copy_range_backward_two_tags(u8*a,u8*b,u8*c){volatile struct{s8 x,y,pad[2],z;s32 v;}t;s32 n;u8*r;t.y=0;t.z=0;t.v=range_copy_zero_tag();n=b-a;if(n>0)r=libc_move_overlapping_bytes(c-n,a,n);else r=c;return r;}
typedef struct{u8*cur;u8*volatile start;u8*end;u8**node;}Iter;
Iter*byte_deque_iter_preincrement(Iter*p){if(++p->cur==p->end){u8**q=p->node+1;u8*v=*q;p->node=q;p->start=v;u8*end=v+128;u8*next=p->start;p->end=end;p->cur=next;}return p;}