typedef struct {u8 pad[16];s32 step,phase,last;u8 pad1c[16];s32 consumed,produced;} Resample4;
void rcv_downsample_pcm16_fractional(Resample4 *ctx,s16 *src,s32 *in_count,s16 *dst,s32 *out_count){
s32 used=0, made=0;
s32 maxout=*out_count,maxin=*in_count;
s32 phase=ctx->phase,step=ctx->step,last=ctx->last;
while(made<maxout){
*dst++=(((*src-last)*phase)>>15)+last;
made++;phase+=step;
last=*src++;used++;
if(used>=maxin)goto done;
while(phase>32767){
last=*src++;phase-=32768;used++;
if(used>=maxin)goto done;
}
}
done:
ctx->phase=phase;ctx->step=step;ctx->last=last;ctx->consumed+=used;ctx->produced+=made;
*in_count=used;*out_count=made;
}