typedef struct {s32 pad[5];s32 pending,last; s32 pad2[4];s32 consumed,produced;} Resample;
void rcv_upsample_pcm16_2x(s32 phase,s16 *in,s32 *nin,s16 *out,s32 *nout){
s64 state_address=phase;
Resample *s=(Resample*)(s32)state_address;
phase=s->pending;
s16 *end;
s32 remain=*nout-phase,n=remain>>1,avail=*nin-1,produced,count,last;
if(n>avail)n=avail;produced=n*2;last=s->last;
if(phase){*out++=last;produced++;phase=0;}
end=in+n;count=n>>4;
while(count>0){count--;
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
*out++=(last+*in)>>1;last=(*out++=*in++);
}
if(__builtin_expect(in!=end,1)){
do{
*out++=(last+*in)>>1;last=(*out++=*in++);
}while(in!=end);
}
if(remain&1){produced++;phase=1;*out=(last+*in)>>1;n++;last=*in;}
{s32 c=s->consumed,p=s->produced;volatile Resample *v=s;v->last=last;v->consumed=c+n;v->produced=p+produced;v->pending=phase;}*nin=n;*nout=produced;
}