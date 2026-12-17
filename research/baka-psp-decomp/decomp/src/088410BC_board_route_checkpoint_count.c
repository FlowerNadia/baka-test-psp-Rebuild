/* identical to script_get_ff70_attribute (matched), with its names changed by decompdecomp */
extern u8 board_map_data[],scenario_session[],game_runtime_flags[],scenario_modes;
typedef struct { void (*f[16])(u8); u32 (*f16)(u8); u32 (*f17)(void); } Ops;
extern Ops scene_api;
typedef struct {void *p[3];void (*destroy)(s32);} Ops2;
extern Ops2 game_heap_api;
extern s32 scenario_work_buffer;
extern s32 (*scenario_phase_handlers[])(void);
extern void scenario_clear_modes_and_free_work(void),scenario_scene_enter(void),scenario_scene_leave(void),scenario_release_noise_overlay(void),scenario_init_buffers(void),audio_restore_resident_bank(void),dialogue_scene_enter_reset(void),voice_set_stop_wait_bypass(s32);
extern void *memset(void *,s32,u32);
u8 board_route_checkpoint_count(void){return board_map_data[10];}
void scenario_request_scene(u8 a,u16 b,u8 c,u16 d){if(c>=9)c=0;scene_api.f16(a);scenario_clear_modes_and_free_work();*(u16*)(game_runtime_flags+4)=b;game_runtime_flags[8]=c;*(u16*)(game_runtime_flags+6)=d;*(u16*)(game_runtime_flags+12)=1;game_runtime_flags[0x47]=1;*(u16*)(scenario_session+16)=b;*(u32*)(scenario_session+0xb4)=d;*(u32*)scenario_session=d;}
s32 scenario_scene_dispatch(void){if(game_runtime_flags[0x47]==1){scenario_scene_enter();game_runtime_flags[0x47]=2;return 0;}if(game_runtime_flags[0x47]==2){if(scenario_phase_handlers[board_map_data[0xc5c]]()){scenario_scene_leave();game_runtime_flags[0x47]=0;return 1;}}return 0;}
void scenario_scene_enter(void){if(scenario_modes==0){if(scenario_work_buffer){game_heap_api.destroy(scenario_work_buffer);scenario_work_buffer=0;}scenario_release_noise_overlay();memset(board_map_data,0,0xcc0);scenario_init_buffers();scenario_session[15]=scene_api.f17();}audio_restore_resident_bank();dialogue_scene_enter_reset();voice_set_stop_wait_bypass(0);game_runtime_flags[0x47]=0;}