typedef struct {s16 origin,p2,distance,p6;u8 count,phase;s8 direction;u8 pad;} Motion;
typedef struct {u8 pad[16];f32 (*wave)(u8);} API8;
extern API8 D_0893C00C;
s32 ui_slide_items_step(Motion*p,s16*out,u16*alpha,u8 fast){
s32 done=0;u8 count=p->count; s8 dir=p->direction;u8 step; s32 savedFast;s32 i;f32 amplitude,v;s16 origin,distance;
savedFast=fast;step=4;if(fast)step=16;
i=0;if(i<count){Motion *cur=p;s16 *dst=out;do{
s32 next=cur->phase+step;cur->phase=next;
if((next&255)<129){cur->phase=0;done=(done+1)&255;}
distance=cur->distance;origin=cur->origin;amplitude=(f32)distance;v=amplitude*(D_0893C00C.wave(cur->phase)+1.0f)*0.5f;
*dst=origin+dir*(s16)(s32)v;dst++;cur++;i++;}while(i<count);}
if(done>=count){if(!alpha)return 1;if(!savedFast){s32 next=*alpha+32;*alpha=next;if((next&65535)<255)return 0;}*alpha=255;return 1;}
if(alpha)*alpha=0;return 0;
}