extern s32 audio_channel0_transition_step_default(s32,s32,s32);
extern u8 D_0896ABF0[];
typedef struct {void *p[18];s32(*read)(void*,s32,s32);} Sv;
extern Sv D_0893C00C;
typedef struct {void*p[8];s32(*check)(s32);} Tb;
extern Tb fade_api;
typedef struct {void*p[8];void(*call)(void);} Tc;
extern Tc scene_api;
typedef struct {u8 p[0xac];u16 id;u8 choice;u8 q[0x95];u8 flag;} AState;
extern AState scenario_session;extern u8 dialogue_script_state[];
extern s32 msg_fade_in_step(s32),msg_play_voice_relative(u16),scenario_run_restore_steps(void);
extern void scenario_draw_frame(void);
void scene24_finish_audio_transition(void){if(audio_channel0_transition_step_default(65535,1,255)){D_0896ABF0[5]=1;D_0896ABF0[0]=8;}}
void scene24_brighten_selection(void){if(D_0893C00C.read(D_0896ABF0+10,8,255))D_0896ABF0[3]=1;}
s32 scenario_fade_in_step(void){if(scenario_session.flag)msg_fade_in_step(255);if(fade_api.check(8)&&msg_fade_in_step(16)){dialogue_script_state[0x186]=scenario_session.choice;if(dialogue_script_state[0x12]==1||msg_play_voice_relative(scenario_session.id))dialogue_script_state[0xc5c]=7;}scenario_draw_frame();return 0;}
s32 scenario_poll_script_setup(void){s32 n=scenario_run_restore_steps();switch(n){case 1:dialogue_script_state[0xc5c]=6;scene_api.call();return 0;case 2:dialogue_script_state[0xc5c]=7;scene_api.call();}return 0;}