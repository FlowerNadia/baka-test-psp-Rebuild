typedef struct {s32 step;u16 interval,timer;} Step;
extern Step ui_counter_step_state;
extern void sound_play_rotating_effect(s32);
s32 ui_counter_step_s16(s16*p,s16 target,u8 sound){
if(ui_counter_step_state.step==0){s32 s=1;if(target<*p)s=-1;ui_counter_step_state.step=s;}
{s32 t=ui_counter_step_state.timer+1;ui_counter_step_state.timer=t;
if((t&65535)>=ui_counter_step_state.interval){
if(sound<38)sound_play_rotating_effect(sound);
ui_counter_step_state.timer=0;
*p+=ui_counter_step_state.step;
if(ui_counter_step_state.step>0){if(*p>=target){*p=target;return 1;}}
else if(ui_counter_step_state.step<0){if(*p<=target){*p=target;return 1;}}
}}return 0;}