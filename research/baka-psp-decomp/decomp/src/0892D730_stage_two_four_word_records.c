s32 is_unicode_scalar_value(u32 a){s32 v=0;if(a<=0x10ffff){u32 r=(a-0xd800)<0x800;v=r<1U;}return v;}
extern void image_allocate_pixels_ex(s32,s32,s32,s32,s32,s32,s32,s32);
void image_allocate_pixels(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g){s32 te=e,tf=f,td=d;image_allocate_pixels_ex(a,b,0,c,td,te,tf,g);}
typedef struct {s32 x,y,z,w;} V4;
typedef struct {V4 a,b;s8 flag;} Pair;
void stage_two_four_word_records(V4*a,V4*b){struct S {s32 pad[2];V4 x,y;Pair p;} raw;volatile struct S *sp=&raw;sp->x.x=a->x;sp->x.y=a->y;sp->x.z=a->z;sp->x.w=a->w;sp->y.x=b->x;s32 by=b->y;volatile V4 *x=&sp->x;sp->y.y=by;sp->y.z=b->z;sp->y.w=b->w;{sp->p.a.x=x->x;s32 xy=x->y;volatile V4 *y=&sp->y;sp->p.a.y=xy;sp->p.a.z=x->z;sp->p.a.w=x->w;sp->p.b.x=y->x;sp->p.b.y=y->y;sp->p.b.z=y->z;{s32 w=y->w;sp->p.flag=0;sp->p.b.w=w;}}}
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
void* deque_byte_iter_advance(void*p,s32 n){s32 cur=F(p,s32,0);s32 off=n+(cur-F(p,s32,4));s32 k,*node,v;if(off>=0&&off<128){F(p,s32,0)=cur+n;return p;}if(off>0)k=off/128;else k=-((s32)((((u32)((-off-1)>>7)>>25)-off)-1)>>7)-1;node=F(p,s32*,12)+k;v=*node;F(p,s32*,12)=node;F(p,s32,4)=v;F(p,s32,8)=v+128;F(p,s32,0)=F(p,s32,4)+(off-(k<<7));return p;}
void byte_deque_iter_swap(u8 **a,u8 **b){u8 *x=*(u8* volatile*)a,*y=*(u8* volatile*)b;u8 c=*x,d=*y;*x=d;*y=c;}
extern void byte_deque_pop_front_free_block(void*);
void byte_deque_pop_front(s32*p){s32 end=p[2]-1,cur=p[0];if(cur!=end)p[0]=cur+1;else byte_deque_pop_front_free_block(p);}
extern void deque_reallocate_map(void*,u32,s32);
void byte_deque_reserve_map_front(s32*p,u32 n){s32 d=p[3]-p[8];u32 t=(u32)(d>>2)>>30;if((u32)((s32)(d+t)>>2)<n)deque_reallocate_map(p,n,1);}