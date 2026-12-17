typedef struct Chunk{void *data;s32 size;u32 a,b;} Chunk;
typedef struct Stream Stream;
typedef struct {void *pad[6];void (*read)(Stream*,s32,s32,Chunk*);void (*put)(Stream*,s32,Chunk*);void (*get)(Stream*,s32,Chunk*);s32 (*size)(Stream*,s32);} Ops;
struct Stream {Ops *ops;};
typedef struct Convert Convert;
struct Convert {u32 pad[2];Stream *in,*out;u8 gap[0x14];s32 max,min;u32 r[2];s32 den,num,block;void (*convert)(Convert*,void*,s32*,void*,s32*);};
extern void sj_split_chunk(Chunk*,s32,Chunk*,Chunk*);
void rcv_convert_sj_loop(Convert *p){
Chunk a,b,c;s32 na,nb;
s32 n=p->in->ops->size(p->in,1)>>1;
if(n>0){s32 m=p->out->ops->size(p->out,0)>>1;if(m>0){
s32 q = n * p->num;
q /= p->den;
n=q<m?q:m;
if(p->min<=n){
s32 useda=0,usedb=0,limit;
n=p->max<n?p->max:n;limit=n/p->block+1;
while(1){if(usedb>=n)break;
m=(limit-useda)*2;
p->in->ops->read(p->in,1,m,&a);
p->out->ops->read(p->out,0,(n-usedb)*2,&b);
na=a.size>>1;nb=b.size>>1;
p->convert(p,a.data,&na,b.data,&nb);
sj_split_chunk(&a,na*2,&a,&c);
p->in->ops->get(p->in,0,&a);p->in->ops->put(p->in,1,&c);
sj_split_chunk(&b,nb*2,&b,&c);
p->out->ops->get(p->out,1,&b);p->out->ops->put(p->out,0,&c);
useda+=na;usedb+=nb;
}
}}}
}