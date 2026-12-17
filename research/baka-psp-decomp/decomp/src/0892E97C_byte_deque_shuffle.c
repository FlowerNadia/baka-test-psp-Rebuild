typedef struct It {u8*cur;union{u8*p;u32 bits;}first;u8*last;u8 **node;} It;
extern void deque_byte_iter_offset(void*,void*,s32);
static __inline__ It *copyit(It*d,It*s){d->cur=s->cur;d->first.p=s->first.p;d->last=s->last;d->node=s->node;return d;}
static __inline__ void advance(It *dst,It *src,s32 n) {
 struct{u8*cur;union{u8*p;u32 bits;}first;u8*last;u8**node;}a;
 a.cur=src->cur;a.first.p=src->first.p;
 s32 off0=a.cur-(u8*)a.first.bits;
 a.last=src->last;a.node=src->node;
 s32 off=n+off0;
 if(off>=0 && off<128) a.cur=a.cur+n;
 else {s32 d=off>0?off/128:-((-off-1)/128)-1;
 u8 **nn=a.node+d; u8 *f=*nn; a.node=nn; a.first.p=f; a.last=f+128; a.cur=(u8*)a.first.bits+(off-d*128);}
 dst->cur=a.cur;dst->first.p=(u8*)a.first.bits;dst->last=a.last;dst->node=a.node;
}
static __inline__ u8 equal(It *a,It *b){return b->cur==a->cur;}
static __inline__ void swapit(It *a,It *b){u8 *p=a->cur,*q=b->cur;u8 c=*q,d=*p;*q=d;*p=c;}
typedef struct {u8*cur;union{u8*p;u32 bits;}first;u8*last;u8**node;} IncIt;
static __inline__ void inc(It*a){if(++a->cur==a->last){u8**nn=a->node+1;u8*f=*nn;a->node=nn;a->first.p=f;a->last=f+128;a->cur=(u8*)a->first.bits;}}
static __inline__ s32 distance(It*x,It*y){return 128*(x->node-y->node)+(x->cur-x->first.p)+(y->last-y->cur)-128;}
typedef struct {s32(*fn)(s32);} Rng;
void byte_deque_shuffle(It *arg0,It *arg1,Rng *arg2){
 struct {u32 pad[2]; It i,tmp,out;} locals;
 Rng *rng=arg2;It *a=arg0;It*b=arg1;
 It*first=a;u8 *begin=first->cur;u8*end=b->cur;if(!(u8)(begin==end)){
 advance(&locals.i,a,1);u8 *next=locals.i.cur;

 It *pt,*po;
 while((u8)(next!=end)){
 s32 off;
 pt=copyit(&locals.tmp,&locals.i);po=&locals.out;s32 nodes=locals.tmp.node-a->node;off=locals.i.cur-locals.i.first.p;
 u8*last=a->last;u8*current=a->cur;s32 span=128*nodes+off;s32 tail=last-current;
 deque_byte_iter_offset(a,po,rng->fn(span+tail-127));
 swapit(po,pt);
 inc(&locals.i);next=locals.i.cur;end=b->cur;
 }
 }
}
