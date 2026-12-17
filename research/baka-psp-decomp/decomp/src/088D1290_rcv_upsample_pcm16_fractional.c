typedef struct {s32 pad[4];s32 step,phase,prev; s32 pad2[4];s32 used,produced;} Resample;
void rcv_upsample_pcm16_fractional(Resample *c,s16 *src,s32 *ns,s16 *dst,s32 *nd){
 s32 in,out,maxout,maxin,phase,step,prev;
 in=0;out=0;maxout=*nd;maxin=*ns;phase=c->phase;step=c->step;prev=c->prev;
 while(out<maxout){
 *dst++=(((*src-prev)*phase)>>15)+prev;out++;phase+=step;
 if(phase<=32767)continue;
 prev=*src++;phase-=32768;in++;if(in>=maxin)break;
 }
 {volatile Resample *v=c;s32 a=c->used,b=c->produced;v->phase=phase;a+=in;b+=out;v->produced=b;v->prev=prev;v->used=a;}*ns=in;*nd=out;
}
