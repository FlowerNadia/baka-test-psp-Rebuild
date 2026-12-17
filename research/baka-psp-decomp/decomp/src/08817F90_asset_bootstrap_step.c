typedef struct T17 {void(*f0)(void),(*f4)(void),(*f8)(void),(*fc)(void);void(*setcb)(void(*)(void));void(*change)(s32);void(*f18)(void),(*f1c)(void),(*f20)(void),(*tick)(void),(*init)(void);u8 pad2c[20];void(*mode)(s32);} T17;
typedef struct T848 {void(*f0)(void),(*f4)(void);void(*init)(s32);} T848;
typedef struct TC00 {void(*init)(void),(*f4)(void),(*start)(void);} TC00;
typedef struct T494 {void(*init)(void);u8 pad4[68];void(*reset)(void);} T494;
extern T17 scene_api;extern T848 fade_api;extern TC00 D_0893C00C;extern T494 window_api;
extern void (*font_dispatch)(void);
extern u8 boot_sequence_state[4],game_runtime_flags[112];
extern s32 asset_startup_requests[15],font_glyph_buffer,asset_resident_base;
extern s32 audio_resident_bank, audio_resident_bank;
extern void game_reset_scenario_and_font(void);
extern void boot_reset_request_progress(void),allocate_game_resource_buffers(void),scenario_reset_session(s32),scenario_set_launch_parameters(s32,s32,s32,s32),slot_groups_init(s32),ui_init_scrollbar_presets(void),ui_init_digit_styles(void),audio_set_resident_bank(s32),audio_mute_all_slot_voices(void),audio_stop_all_immediate(void),audio_set_volume_ramp_duration(s32,s32),texture_init_memory_bases(void),snapshot_reset_all(void),boot_init_splash(u8),init_jis_unicode_tables(void),dialog_clear_work_areas(void),media_playback_init(s32,s32,s32,s32),asset_clear_load_state(void);
extern s32 poll_async_sequence(void),boot_splash_tick(void),texture_init_resident_assets_step(void);
inline static void first_init(s32 flag){
 if(flag!=0) return;
 D_0893C00C.init();D_0893C00C.start();{void (*cbsetter)(void(*)(void))=scene_api.setcb; cbsetter(game_reset_scenario_and_font);}
 allocate_game_resource_buffers();texture_init_memory_bases();snapshot_reset_all();window_api.init();
 asset_startup_requests[3]=font_glyph_buffer;asset_startup_requests[7]=asset_resident_base;asset_startup_requests[11]=audio_resident_bank;
}
void asset_bootstrap_step(void){
 s32 state;
 scene_api.tick();
 state=boot_sequence_state[0];
 switch(state){
 case 0:
 fade_api.init(0);scene_api.init();audio_stop_all_immediate();
 first_init(boot_sequence_state[2]);
 audio_set_resident_bank(audio_resident_bank);media_playback_init(255,0,0,0);asset_clear_load_state();dialog_clear_work_areas();window_api.reset();
 scenario_reset_session(0);scenario_set_launch_parameters(65535,0,0,0);slot_groups_init(0);boot_reset_request_progress();game_reset_scenario_and_font();audio_mute_all_slot_voices();ui_init_digit_styles();ui_init_scrollbar_presets();
 boot_sequence_state[0]=1;break;
 case 1:if(poll_async_sequence()==1)boot_sequence_state[0]=2;break;
 case 2:if(texture_init_resident_assets_step()){boot_init_splash(boot_sequence_state[2]);boot_sequence_state[0]=3;}break;
 case 3:if(boot_sequence_state[2] || boot_splash_tick())boot_sequence_state[0]=4;break;
 default:
 boot_sequence_state[0]=0;font_dispatch();
 if(boot_sequence_state[2]==0)init_jis_unicode_tables();
 game_runtime_flags[21]=0;scene_api.mode(10);audio_set_volume_ramp_duration(0,0);
 if(boot_sequence_state[2]==0)scene_api.change(9);else scene_api.change(1);
 boot_sequence_state[2]=1;break;
 }
}
