extern s32 audio_channel0_transition_step(s32,s32,s32,s32),install_read_warning_tick(void);
extern struct {u8 pad[0xb4];s8 state;} title_scene_state;
void title_fade_in_and_check_install(void){s32 mode=2; s32 result=audio_channel0_transition_step(0,mode,8,255);if(result){result=install_read_warning_tick();if(result)title_scene_state.state=5;}}