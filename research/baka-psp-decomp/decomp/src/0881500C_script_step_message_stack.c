typedef struct {s32 pad,phase;u8 x[3],flag,c,d,e;} Fade;
extern Fade dialogue_script_state; extern u8 scenario_session[];
extern s32 (*fade_api[])(void);
extern s32 msg_select_transition_step(s32,s32);
extern void msg_fade_out_step(s32);
void script_step_message_stack(void){
s32 t; u8 old;
dialogue_script_state.c=0;dialogue_script_state.e=0;
if(scenario_session[0x144]==1){
if(fade_api[3]())scenario_session[0x145]=64;
old=scenario_session[0x145];t=old+msg_select_transition_step(1,64);
scenario_session[0x145]=t;
if((t&255)>=64){scenario_session[0x144]=2;scenario_session[0x145]=64;dialogue_script_state.flag=0;}}else if(scenario_session[0x144]==3){
if(fade_api[3]())scenario_session[0x145]=0;
old=scenario_session[0x145];t=old-msg_select_transition_step(1,64);
scenario_session[0x145]=t;
if((t&255)>=64){scenario_session[0x144]=0;scenario_session[0x145]=0;dialogue_script_state.flag=3;msg_fade_out_step(255);}}else {if(scenario_session[0x144]==0){scenario_session[0x144]=0;scenario_session[0x145]=0;scenario_session[0x146]=0;scenario_session[0x147]=0;dialogue_script_state.flag=3;
}dialogue_script_state.phase+=2;
}}