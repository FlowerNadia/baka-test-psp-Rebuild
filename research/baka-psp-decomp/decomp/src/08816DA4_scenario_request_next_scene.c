typedef struct {u8 p0[14];u8 mode;u8 pF[145];u16 a;u16 pA2;u16 b;} StateD0;
typedef struct {u8 p0[0x954];u8 a,b;u8 p956[0x306];u8 busy;} StateDE;
typedef struct {u8 p0[12];u16 mode;u8 state;u8 pF[6];u8 flag;u8 p16[49];u8 last;} StateEB;
typedef struct {void *p0[5];void (*action)(s32);void *p18[10];void (*set)(s32);s32 (*get)(void);} Ops;
extern StateD0 scenario_session;extern StateDE dialogue_script_state;extern StateEB game_runtime_flags;extern u8 scenario_modes[];extern Ops scene_api;
extern void scenario_clear_modes_and_free_work(void),scenario_release_buffers(void);
extern void game_set_next_scene(u16,u16,u16,u16);
s32 scenario_request_next_scene(void) {
 s32 action; union {s64 wide; s32 low;} result; void (*cb)(s32); StateEB *eb;
 scenario_session.mode=3;
 if(scenario_modes[2]==1) {
 switch(dialogue_script_state.b) {
 case 0:scene_api.set(3);action=4;eb=&game_runtime_flags;result.low=1;break;
 case 1:scene_api.set(3);action=5;eb=&game_runtime_flags;result.low=1;break;
 case 2:scene_api.set(3);game_set_next_scene(scenario_session.a,scenario_session.b,65535,65535);cb=scene_api.action;action=7;eb=&game_runtime_flags;result.low=1;break;
 case 4: {
 scenario_release_buffers();scenario_clear_modes_and_free_work();
 s32 value=scene_api.get(); cb=scene_api.action; eb=&game_runtime_flags;result.low=1;
 if(value==15 || game_runtime_flags.mode==2) action=15;
 else {game_runtime_flags.flag=0;action=0;}
 break; }
 default:dialogue_script_state.a=5;dialogue_script_state.busy=6;return 0;
 }
 } else { cb=scene_api.action;eb=&game_runtime_flags;result.low=1; if(scenario_modes[2]==2) {
 scenario_release_buffers();scenario_clear_modes_and_free_work();scene_api.set(3);action=18;
 } else {scenario_release_buffers();action=scene_api.get();} }
 cb=scene_api.action; eb->state=0;dialogue_script_state.busy=0;cb(action);eb->last=0;return result.low;
}
