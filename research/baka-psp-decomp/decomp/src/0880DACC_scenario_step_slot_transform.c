typedef struct {s16 x,y;u8 pad4[12];u8 r,g,b,pad13;s16 scale,angle;} Transform;
typedef struct {Transform from,to;u16 ticks[9][2];u8 pad54[8];s16 ax,ay;s8 mode;u8 pad61;u16 flags;u8 frozen;u8 pad65[3];} Motion;
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern u8 dialogue_script_state[],scenario_modes[];
void scenario_step_slot_transform(u16 id,Transform*out){
Motion*p=(Motion*)(id*104);p=(Motion*)((u32)p+(u32)(dialogue_script_state+0x95c));
if(id<7 && p->flags){
if(p->flags&1){s32 mode=p->mode;s32 t=p->ticks[0][1];s32 active=mode&15;s32 x=p->from.x,v=p->to.x;
if(active){f32 dt=t/60.0f;out->x=x+(s32)(v*dt+p->ax*dt*dt*0.5f);}
else out->x=x+(v-x)*(s32)t/p->ticks[0][0];}
if(p->flags&2){s32 mode=p->mode;s32 t=p->ticks[1][1];s32 active=mode&240;s32 x=p->from.y,v=p->to.y;
if(active){f32 dt=t/60.0f;out->y=x+(s32)(v*dt+p->ay*dt*dt*0.5f);}
else out->y=x+(v-x)*(s32)t/p->ticks[1][0];}
if((p->flags&32)&&!p->frozen)out->scale=p->from.scale+(p->to.scale-p->from.scale)*p->ticks[5][1]/p->ticks[5][0];
if((p->flags&256)&&!p->frozen){
out->r=p->from.r+(p->to.r-p->from.r)*p->ticks[8][1]/p->ticks[8][0];
out->g=p->from.g+(p->to.g-p->from.g)*p->ticks[8][1]/p->ticks[8][0];
out->b=p->from.b+(p->to.b-p->from.b)*p->ticks[8][1]/p->ticks[8][0];}
if(p->flags&64)out->angle=p->from.angle+(p->to.angle-p->from.angle)*p->ticks[6][1]/p->ticks[6][0];
if(!scenario_modes[3]){s32 i=0;union {Motion*p;u32 word;} cursor;cursor.p=p;for(;i<9;i++,cursor.p=(Motion*)((u8*)cursor.p+4)){u16 duration=cursor.p->ticks[0][0];if(duration){s32 next=cursor.p->ticks[0][1]+1;cursor.p->ticks[0][1]=next;if(duration<(next&65535)){
switch(i){case 0:p->from.x=out->x;p->to.x=0;p->mode&=~15;break;
case 1:p->from.y=out->y;p->to.y=0;p->mode&=~240;break;
case 5:p->from.scale=out->scale;break;
case 8:p->from.r=out->r;p->from.g=out->g;p->from.b=out->b;break;
case 6:out->angle%=360;p->from.angle=out->angle;break;}
p->flags&=~(1<<i);cursor.p->ticks[0][0]=0;cursor.p->ticks[0][1]=0;}}}}
}}