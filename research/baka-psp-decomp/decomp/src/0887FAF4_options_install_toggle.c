typedef struct {u8 pad[0xB3];u8 state;u8 pad2[4];u16 x,y;u8 a,b;} UI1;
extern UI1 options_scene_state; extern u8 system_save_live[];
s32 audio_channel_is_idle(s32); s32 install_bind_manifest(s32);
void options_check_slot_zero_resume(void); void options_check_slot_one_resume(void);
void voice_play_group_for_character(s32,s32); s32 audio_channel0_transition_step_default(s32,s32,s32);s32 audio_channel1_transition_step(s32,s32);
u8 options_install_toggle(void){
if(options_scene_state.state==1){if(audio_channel_is_idle(0)&&audio_channel_is_idle(1)){
system_save_live[0x15FC]^=1;
if(install_bind_manifest(system_save_live[0x15FC])==-1)system_save_live[0x15FC]=0;
options_check_slot_zero_resume();options_check_slot_one_resume();
options_scene_state.state=0;
if(system_save_live[0x15FC])voice_play_group_for_character(98,255);else voice_play_group_for_character(99,255);
} } else {
if((!options_scene_state.a || audio_channel0_transition_step_default(options_scene_state.x,0,255)) &&
((options_scene_state.a=0,!options_scene_state.b)||audio_channel1_transition_step(options_scene_state.y,0))){
options_scene_state.b=0;return 1;
}
}return 0;}