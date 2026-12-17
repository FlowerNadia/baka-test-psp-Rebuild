typedef struct{u8 pad[0xb4];u8 state;u8 p5;u8 value;u8 p7[2];u8 counter;u8 pa[2];u16 timer;u8 tail[10];} State;
extern State title_scene_state;
extern s32 title_assets_ready(void),install_read_warning_tick(void),audio_channel0_transition_step(void*,u8,u8,u8),media_playback_tick(s32);
extern void title_reset_draw_mode(u8),sound_play_rotating_effect(s32);
extern struct{u8 pad[16];s32(*query)(s32);}pad_api;
void title_finish_loading_tick(void){if(title_assets_ready()){title_scene_state.state=4;title_reset_draw_mode(title_scene_state.value);}}
void title_fade_in_and_check_install(void){s32 a=2;void*p=0;if(audio_channel0_transition_step(p,a,8,255)&&install_read_warning_tick())title_scene_state.state=5;}
void title_wait_intro_tick(void){if(media_playback_tick(0)){s32 n=title_scene_state.counter+1;title_scene_state.counter=n;if((u8)n>0)title_scene_state.counter=0;title_scene_state.state=3;}}
void title_start_prompt_tick(void){s32 n=title_scene_state.timer+1;title_scene_state.timer=n;if((u16)n>1200){title_scene_state.state=7;return;}if(pad_api.query(0)&8){sound_play_rotating_effect(0);title_reset_draw_mode(1);title_scene_state.state=8;title_scene_state.timer=48;}}