typedef struct {void *data;s32 size;s32 x,y;} Chunk;
typedef struct Stream Stream;
typedef struct {void *pad[6];void (*get)(Stream*,s32,s32,Chunk*);void (*put)(Stream*,s32,Chunk*);void (*consume)(Stream*,s32,Chunk*);s32 (*query)(Stream*,s32);} Ops;
struct Stream {Ops *ops;};
typedef struct Convert Convert;
struct Convert {s32 a,b;Stream *input,*output;u8 pad[0x14];s32 max,min;u8 gap[0x10];s32 ratio;s32 convert;};
extern void sj_split_chunk(Chunk*,s32,Chunk*,Chunk*);
static inline void cvt(void*in,s32*n,void*out,s32*m,Convert*p){((void(*)(Convert*,void*,s32*,void*,s32*))p->convert)(p,in,n,out,m);}
void rcv_convert_sj_chunk(Convert *p){
 Chunk in,out,tmp;
 s32 n,m;
 p->input->ops->get(p->input,1,p->input->ops->query(p->input,1),&in);
 p->output->ops->get(p->output,0,p->output->ops->query(p->output,0),&out);
 if(__builtin_expect(in.size>0,1)){
  if(__builtin_expect(out.size>0,1)){
    s32 ins=in.size>>1;
    s32 outs=out.size>>1;
    s32 prod=ins*p->ratio;
    n=ins;
    m=prod<outs?prod:outs;
    if(__builtin_expect(m>=p->min,1))goto ok;
  }
 }
 p->input->ops->put(p->input,1,&in);
 p->output->ops->put(p->output,0,&out);
 return;
ok:
 m=m<p->max?m:p->max;
 cvt(in.data,&n,out.data,&m,p);
 {
  s32 out_bytes=m*2;
  sj_split_chunk(&in,n*2,&in,&tmp);
  p->input->ops->consume(p->input,0,&in);
  p->input->ops->put(p->input,1,&tmp);
  sj_split_chunk(&out,out_bytes,&out,&tmp);
  p->output->ops->consume(p->output,1,&out);
  p->output->ops->put(p->output,0,&tmp);
 }
}