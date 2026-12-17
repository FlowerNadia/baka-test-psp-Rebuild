typedef struct{u32 id,offset;} Channel;
typedef struct{u8 p[14];u16 count;u8 q[4];u32 offset;} Track;
typedef struct{u32 a0,flags;u8 pad[0x28];f32 low,high,speed,time,frac;s32 a44,a48,a4c,a50;Track**tracks;s32 count,index;} Anim;
extern void animEvaluateKeyframeChannel(Anim*,Channel*,void*,f32);
extern const f32 D_0895706C;
static inline f32 adjust(f32 next,f32 old,f32 lo,f32 hi,u32 flags){
f32 result=next;
if(hi<=next&&old<=hi&&next!=old){result=hi;if(!(flags&128))result=lo;}
else if(next<=lo&&lo<=old&&next!=old){result=lo;if(!(flags&128))result=hi;}
return result;}
void gim_anim_update(Anim*p,s32 flags,f32 dt){
if(p && (p->flags&16)){
if(flags&1){p->time=adjust(p->time+p->speed*dt,p->time,p->low,p->high,p->flags);}
if(flags&2){s32 idx=p->index;f32 t=p->time;
if(idx>=0 && idx<p->count){s32 i=0;Track*tr=p->tracks[idx];Channel*c=(Channel*)((u8*)tr+tr->offset);
if(__builtin_expect(tr->count!=0,1)){do{animEvaluateKeyframeChannel(p,c,(u8*)tr+c->offset,t);i++;c++;}while(i<tr->count);}}
else{s32 n,next;if(t>=0.0f)n=(s32)t;else n=(s32)(t+D_0895706C)-8388608;next=n+1;
p->frac=t-(f32)n;p->a48=next;p->a4c=n;p->a44=n;p->a50=next;}
}
}
}