typedef struct{u8 pad[5];u8 state;s16 timer;u8 pad8;u8 frame;u8 padA[18];f32 alpha;}Obj;
extern Obj*battle_get_fighter(s32);
s32 battle_step_fighter_entrance(u8 id){s32 done=0;Obj*p=battle_get_fighter(id);s32 frame=p->frame+1; s32 state=p->state;p->frame=frame;if((frame&255)>=4){state++;p->frame=0;p->state=state;if((state&255)>=2){p->state=2;done=1;}state=p->state;if(state==1)p->alpha=0.5f;}
{s32 timer=p->timer-4;p->timer=timer;if((s16)timer<0){done++;p->timer=0;done&=255;}}
if(state>0){f32 alpha=p->alpha+0.08f;p->alpha=alpha;if(!(alpha<1.0f)){done++;p->alpha=1.0f;done&=255;}}
return (done<3)^1;}