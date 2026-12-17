typedef struct V5 {s32(*vt[12])(void*);} V5;
typedef struct O5 {V5*vt;} O5;
typedef struct R5 {O5*obj;s8 state,mode;s16 pad;void*stream;} R5;
typedef struct P5 {u8 pad0[8];O5*voice;u32 padC;s32 current,next;R5 req[5];u32 pad54;s32 ready;u8 pad5C[8];s32 flag,pad68,active;u8 pad70[0x4c];s32 bias,padC0,rate;u8 padC8[12];s32 pending,apply;} P5;
extern char D_0894D2AC[];
extern void acs_report_error(char*),acssnd_lock(void),acssnd_unlock(void),acssnd_dispatch_start(P5*,void*),acssnd_begin_fade_in(P5*,R5*,s32,s32),acssnd_begin_fade_out(P5*,R5*,s32,s32),acssnd_advance_voice(P5*);
typedef struct I5 {O5*voice;u32 pad;s32 current,next;R5 req[5];} I5;
static inline s32 status5(I5*p,s32 i){return p->req[i].obj->vt->vt[11](p->req[i].obj);}
void ACSSND_Start(P5*p,void*q){
 s32 start=0,pos,neg;
 if(!p->ready){acs_report_error(D_0894D2AC);return;}
 acssnd_lock();
 pos=0;
 neg=-p->bias;
 if(p->bias>=0){pos=p->bias;neg=0;}
 if(p->apply==1){p->apply=0;p->rate=p->pending;p->pending=0;}
 if(p->flag){
 if(!p->active)acssnd_advance_voice(p);
 if(status5((I5*)((u8*)p+8),p->next)!=0)
 acssnd_begin_fade_out(p,&p->req[p->next],neg,2);
 if(status5((I5*)((u8*)p+8),p->next)==2)
 acssnd_begin_fade_in(p,&p->req[p->current],pos,0);
 else acssnd_begin_fade_in(p,&p->req[p->current],0,0);
 start=1;
 }else{
 if(p->voice->vt->vt[11](p->voice)!=0)acssnd_begin_fade_out(p,&p->req[p->current],0,1);
 else{acssnd_begin_fade_in(p,&p->req[p->current],0,0);start=1;}
 }
 acssnd_unlock();
 if(start==1)acssnd_dispatch_start(p,q);
}