typedef struct {u8 pad[0x954];u8 state,mode,x,flag;u8 pad958[2];s16 volume;} MenuState;
extern MenuState dialogue_script_state;
extern u8 scenario_modes[];
typedef struct {u8 pad[0xa0];u16 a0,a2,a4;} InputState;
extern InputState scenario_session;
extern void (*scenario_overlay_two_handlers[])(void);
typedef struct {void *pad[9];s32(*check)(s32);} MenuAPI;
extern MenuAPI fade_api;
typedef struct {void *pad[18];s32(*read)(void*,s32,s32);} ReadAPI;
extern ReadAPI D_0893C00C;
extern s32 audio_transition_both_to_sentinel(s32);
extern s32 msg_fade_in_step(s32),script_transition_track_a_step(u16),script_transition_track_b_step(u16,s32);
extern void screenshot_reset(void),system_menu_set_alpha(u16);
void scenario_overlay_two_begin(u8 a){if(a<2){dialogue_script_state.flag=a;dialogue_script_state.state=0;}}
void scenario_dispatch_overlay_two(void){scenario_overlay_two_handlers[dialogue_script_state.state]();}
s32 scenario_menu_finish_selection_step(void){s32 result;switch(dialogue_script_state.mode){case 0:case 1:case 4:result=audio_transition_both_to_sentinel(1);break;case 2:result=fade_api.check(8);break;default:result=1;break;}if(result){dialogue_script_state.state=0;scenario_modes[2]=1;return 2;}return 0;}
s32 scenario_menu_return_from_screenshot(void){s32 n=msg_fade_in_step(32);n+=D_0893C00C.read(&dialogue_script_state.volume,32,255);if(script_transition_track_a_step(scenario_session.a0)&&script_transition_track_b_step(scenario_session.a4,0))n++;if(n>=3){screenshot_reset();dialogue_script_state.state=5;dialogue_script_state.flag=0;}system_menu_set_alpha(dialogue_script_state.volume);return 0;}