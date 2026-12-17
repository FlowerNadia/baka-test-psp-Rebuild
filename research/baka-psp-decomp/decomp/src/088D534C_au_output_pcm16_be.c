typedef struct AudioWork { s32 x,state; void *decoder; s16 z; s8 channels; u8 pad[0x39]; u16 *src; s32 max; s32 pad50[3]; u16 *dst; s32 capacity,plane,pos,count,unused; s32 pad74; s32 (*get)(void*,s32*,s32*,s32*); void *getctx; void (*done)(void*,s32,s32); void *donectx; s32 pad88[2]; s32 frames,bytes; } AudioWork;
extern s32 adx_decode_job_get_state(void*);
void au_output_pcm16_be(AudioWork *p){
    u16 *src=p->src;
    if(p->state==1){
        if(adx_decode_job_get_state(p->decoder)==0){
            s32 pos,n,i;
            u16 *dst,*d;
            u16 v;
            p->get(p->getctx,&p->pos,&p->count,&p->unused);
            pos=p->pos;
            n=p->capacity-pos;
            if(p->count<n)n=p->count;
            if(p->max<n)n=p->max;
            dst=p->dst;
            d=dst+pos;
            if(p->channels==2){dst+=p->plane+pos;i=0;if(n>0){u16 *s=src;for(;i<n;i++){v=s[0];d[i]=(v<<8)|(v>>8);v=s[1];dst[i]=(v<<8)|(v>>8);s+=2;}}}
            else {for(i=0;i<n;i++){v=src[i];d[i]=(v<<8)|(v>>8);}}
            p->state=2;
            p->bytes=n*p->channels*2;
            p->frames=n;
        }
    }
    if(p->state==2){
        p->done(p->donectx,p->bytes,p->frames);
        p->state=3;
    }
}