typedef struct Env { s8 state; s32 step,time,start,delay,duration; s8 type; s32 value,pos,target; } Env;
s32 acsfdr_position_to_volume(Env*,s32); s32 acsfdr_volume_to_position(Env*,s32); void acsfdr_invoke_start_callback(Env*); void acsfdr_invoke_end_callback(Env*);
void criEnvelopeUpdate(Env *p) {
s8 state=p->state;
if(state && ++p->time >= p->delay) {
if(state==1) {state=2;p->state=2;acsfdr_invoke_start_callback(p);}
if(state==2) {
s32 pos=p->pos+p->step;
pos=pos>0?pos:0; p->pos=pos<0x316938?pos:0x316938;
p->value=acsfdr_position_to_volume(p,p->pos);
if ((p->step>0 && p->value>=p->target) || (p->step<0 && p->value<=p->target) || p->step==0) {
p->value=p->target; state=3;p->pos=acsfdr_volume_to_position(p,p->value);p->start=p->time;p->state=3;
}}
if(state==3 && p->time-p->start>=p->duration) {p->state=0;acsfdr_invoke_end_callback(p);}
}}
