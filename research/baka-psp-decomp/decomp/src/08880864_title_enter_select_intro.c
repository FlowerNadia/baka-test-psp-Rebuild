typedef struct {u8 p0[0x5C];u16 value;u8 p1[0x56];u8 state,flag,mode,choice;u8 p2;u8 flag9;u8 p3[2];u16 timer;} State;
extern State title_scene_state;
typedef s32(*CB)(void*,s32,s32);extern struct {u8 p[0x48];CB a,b;} D_0893C00C;
extern struct{u8 p[0x4C];s32(*get)(void);} scene_api;
extern u8 game_runtime_flags[];
extern s32 audio_channel0_transition_step(s32,s32,s32,s32),title_artwork_sequence_step(void),cursor_step_wrap(void*,s32,s32,s32);
extern void title_reset_draw_mode(s32),title_begin_scroll(s32),sound_play_rotating_effect(s32);
void title_fade_to_intro_tick(void){if(audio_channel0_transition_step(65535,1,8,255)){title_scene_state.state=1;title_scene_state.flag=0;title_scene_state.value=0;}}
void title_wait_artwork_sequence(void){s32 n;if(title_artwork_sequence_step()){n=D_0893C00C.b(&title_scene_state.value,32,0);if(n+D_0893C00C.a((u8*)&title_scene_state+0x5E,32,255)>=2){title_scene_state.state=9;title_scene_state.mode=2;title_reset_draw_mode(2);}}}
s32 title_selection_move(s8 a){title_begin_scroll(a);if(cursor_step_wrap(&title_scene_state.choice,a,6,1)!=2)sound_play_rotating_effect(2);title_scene_state.timer=0;return 0;}
void title_enter_select_intro(void){s32 n=scene_api.get();s8 v;
if(n==9||n==11||n==12||n==0||n==1){v=1;if(game_runtime_flags[0x17])v=3;title_scene_state.state=v;title_scene_state.flag=0;title_scene_state.choice=0;title_scene_state.mode=1;game_runtime_flags[0x17]=0;title_scene_state.flag9=0;return;}
title_scene_state.state=3;title_scene_state.flag=0;title_scene_state.choice=game_runtime_flags[0x16];title_scene_state.mode=2;game_runtime_flags[0x17]=0;title_scene_state.flag9=0;}
