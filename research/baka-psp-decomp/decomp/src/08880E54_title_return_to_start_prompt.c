typedef struct State803 {u8 pad0[0x63];u8 timer;u8 pad1[0x50];u8 state;u8 pad2;u8 flag;u8 mode;u8 tail[16];} State803;
extern State803 title_scene_state;
extern void title_reset_draw_mode(s32);
extern s32 audio_channel0_transition_step_default(s32,s32,s32),title_reverse_artwork_tick(void),title_scroll_lock_tick(void),input_map_poll(void*,s32);
typedef s32 (*CB803)(void*,s32,s32);
extern struct {u8 pad[0x48];CB803 a,b;} D_0893C00C;
void title_return_to_start_prompt(void){title_scene_state.state=6;title_scene_state.flag=1;title_reset_draw_mode(1);}
void title_depart_fade_tick(void){s32 a=0;if(title_scene_state.mode!=3)a=65535;if(++title_scene_state.timer>=31){title_scene_state.timer=30;if(audio_channel0_transition_step_default(a,1,255))title_scene_state.state=13;}}
void title_close_menu_tick(void){s32 n;if(title_reverse_artwork_tick()){n=D_0893C00C.a((u8*)&title_scene_state+0x5C,32,255);if(n+D_0893C00C.b((u8*)&title_scene_state+0x5E,32,0)>=2)title_scene_state.state=11;}}
void title_selection_tick(void){s32 n;if(title_scroll_lock_tick()){n=input_map_poll(&title_scene_state,0);if(n==-1)title_scene_state.state=12;else if(n==-2)title_scene_state.state=10;}}