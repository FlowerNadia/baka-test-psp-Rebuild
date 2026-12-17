typedef struct {u8 p[0x48];u32 buttons;u8 q[0x1d4];u8 a,b,count,enabled;u8 r[0x8c];s16 value;u8 s[0x9a8];s16 timer;} State;
extern State dialogue_script_state;
void msg_step_hold_to_hide(s8 delta){State*p=&dialogue_script_state;
if(p->enabled && p->a!=1 && p->b!=1){
if((p->value==255 || p->count>=10) && (p->buttons&0x4000)){
s32 count=p->count+1;p->count=count;if((u8)count>=11){s32 v;p->count=10;p->b=2;v=p->value-delta;p->value=v;if((s16)v<0)p->value=0;}
}else{s32 v=p->value+delta;p->count=0;p->value=v;if((s16)v>=255){p->timer=0;p->value=255;p->b=0;}}
}}