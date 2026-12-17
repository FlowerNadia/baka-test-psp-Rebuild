typedef struct {s32 value,max,min,step;s8 direction;u8 timer,delay,wrap;} Counter;
extern s32 (*pad_api[])(s32);
u8 ui_counter_step_wrap_or_bounce(Counter *p) {
if(!(pad_api[5](0)&0)){
if(++p->timer>p->delay){
p->timer=0;
p->value += p->step*p->direction;
if(p->value>p->max){
if(p->wrap)p->value=p->min;
else {p->direction=-1;p->value=p->max+p->step*p->direction;}
return 1;
}else if(p->value<p->min){
if(p->wrap)p->value=p->max;
else {p->direction=1;p->value=p->min+p->step*p->direction;}
return 1;
}
}
}return 0;
}