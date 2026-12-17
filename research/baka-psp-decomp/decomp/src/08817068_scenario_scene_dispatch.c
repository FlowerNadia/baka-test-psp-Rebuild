extern u8 dialogue_script_state[],scenario_modes;
typedef struct {u32 a;u16 b,c;u8 d;u8 pad[3];u16 e;u8 pad2[57];u8 state;} Transition;
typedef struct {u32 a;u8 pad[11];u8 b;u16 c;u8 pad2[162];u32 d;} Main;
extern Transition game_runtime_flags; extern Main scenario_session;
typedef struct { void (*f[16])(u8); u32 (*f16)(u8); u32 (*f17)(void); } Ops;
extern Ops scene_api;
typedef struct {void *p[3];void (*destroy)(s32);} Ops2;
extern Ops2 game_heap_api;
extern s32 scenario_work_buffer;
extern s32 (*scenario_phase_handlers[])(void);
extern void scenario_clear_modes_and_free_work(void),scenario_scene_enter(void),scenario_scene_leave(void),scenario_release_noise_overlay(void),scenario_init_buffers(void),audio_restore_resident_bank(void),dialogue_scene_enter_reset(void),voice_set_stop_wait_bypass(s32);
extern void *memset(void *,s32,u32);
u8 script_get_ff70_attribute(void){return dialogue_script_state[10];}
void scenario_request_scene(s32 aa,s32 bb,s32 cc,s32 dd){u16 b;u16 d;u8 c;u8 a;c=cc;b=bb;a=aa;d=dd;if(c>=9)c=0;scene_api.f16(a);scenario_clear_modes_and_free_work();game_runtime_flags.b=b;game_runtime_flags.d=c;game_runtime_flags.c=d;game_runtime_flags.e=1;game_runtime_flags.state=1;scenario_session.c=b;scenario_session.d=d;scenario_session.a=d;}
u32 scenario_scene_dispatch(void){switch(game_runtime_flags.state){case 1:scenario_scene_enter();game_runtime_flags.state=2;break;default:if(game_runtime_flags.state==2){if(scenario_phase_handlers[dialogue_script_state[0xc5c]]()){scenario_scene_leave();game_runtime_flags.state=0;return 1U;}}break;}return 0U;}
void scenario_scene_enter(void){if(scenario_modes==0){if(scenario_work_buffer){game_heap_api.destroy(scenario_work_buffer);scenario_work_buffer=0;}scenario_release_noise_overlay();memset(dialogue_script_state,0,0xcc0);scenario_init_buffers();scenario_session.b=scene_api.f17();}audio_restore_resident_bank();dialogue_scene_enter_reset();voice_set_stop_wait_bypass(0);game_runtime_flags.state=0;}