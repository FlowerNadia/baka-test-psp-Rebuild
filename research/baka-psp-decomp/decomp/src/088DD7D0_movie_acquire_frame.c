typedef struct Packet {void *data;s32 pad,one,two,pad10,time;} Packet;
typedef struct {Packet *packet;u32 size;s32 a,b;} Request;
typedef struct Stream Stream;typedef struct {u32 unused[6],get,back,consume;} VTable;
struct Stream {VTable *vt;};
typedef struct {s32 pad0[4],state;u8 pad14[16];s32 timer;u8 pad28[16];s32 value38;u8 pad3c[20];s32 value50;u8 pad54[348];void *statusctx;u8 pad1b4[292];Stream *stream;u8 pad2dc[12];s32 counter,pad2ec,tolerance;u8 pad2f4[8];void *decoder;u8 pad300[12];u32 numerator,denominator;s32 decision,last;} Sound;
typedef struct {void *data;s32 counter,value,one,two,stamp,rate,number,time,rate2;} Output;
s32 movie_get_status(Sound*);void movie_audio_get_queue_timestamp(void*,s32*);s32 movie_classify_sync_delta(Sound*,f32,f32);s32 movie_reader_get_status(void*);s32 movie_audio_pending_samples(void*);
extern const f32 D_0895704C,D_08957050;
static inline s32 readyAtClock(Sound*a,Packet*p,s32 *clock){s32 range,delta;movie_audio_get_queue_timestamp(a->decoder,clock);range=a->tolerance*2;delta=*clock-p->time;if(delta>=-range)return 1;if(range>=delta)return 0;return 1;}
void movie_acquire_frame(Sound *a,volatile Output *out){
Request req;f32 time,frame,difference;s32 clock;Stream *stream;Packet *p;s32 state,mode,decision,accept,status,range,delta,cachedCounter;
out->data=0;
state=movie_get_status(a);if(state!=2)return;
stream=a->stream;((void(*)(Stream*,s32,s32,Request*))stream->vt->get)(stream,1,0x7fffffff,&req);
if(req.size<32)goto back;
mode=a->state;p=req.packet;
if(mode==state){
if(a->timer<0)goto back;
{u32 num=a->numerator,den=a->denominator;time=(f32)num*D_0895704C/(f32)den;frame=(f32)a->counter*D_08957050;difference=time-frame;accept=1;decision=movie_classify_sync_delta(a,time,frame);}
if(__builtin_expect(decision>0,1) && __builtin_expect(decision<3,1)){
status=movie_reader_get_status(a->statusctx);
if(movie_audio_pending_samples(a->decoder)==0 && ((status==3)|(status==1)) && a->timer>=a->last+2)accept=0;
}else accept=0;
if(accept==1)goto back;
a->decision=decision;
}else if(mode==4){
if(!readyAtClock(a,p,&clock))goto back;
}else {if(a->timer*500 < a->counter*1000-500)goto back;}
cachedCounter=a->counter;
emit:{s32 counter=cachedCounter,ms; s32 one,two,value,stamp,next,timer;void *data;VTable *vt;
out->counter=counter;ms=counter*1000;one=p->one;data=p->data;out->one=one;
two=p->two;value=a->value50;vt=stream->vt;out->two=two;stamp=a->value38;
out->rate2=29970;out->stamp=stamp;out->time=ms;out->rate=29970;out->number=counter;
next=a->counter;timer=a->timer;out->data=data;a->last=timer;out->value=value;a->counter=next+1;
((void(*)(Stream*,s32,Request*))vt->consume)(stream,2,&req);} return;
back:((void(*)(Stream*,s32,Request*))stream->vt->back)(stream,1,&req);
}
