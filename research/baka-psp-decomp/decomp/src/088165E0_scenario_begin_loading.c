extern void (*scene_api[])(void);
extern void (*fade_api[])(void);
typedef struct {u8 pad[0xC5C]; u8 flag; u8 pad2; u16 timer;} Tail;
extern Tail dialogue_script_state;
extern u8 scenario_session[], game_runtime_flags[], scenario_modes;
extern void audio_stop_all_immediate(void);
extern void sound_stop_primary_effect_id(s32);
extern s32 audio_channel_get_current_id(s32);
extern void asset_reset_load_steps(void);
s32 scenario_begin_loading(void) {
u16 n,m; s32 test; u16 *a,*b; u8 *p;
scene_api[9](); p=game_runtime_flags;
if(p[0x47]) sound_stop_primary_effect_id(65535);
else {
 if(!scenario_modes) {
  if(!p[14]) audio_stop_all_immediate();
  else {
    n=audio_channel_get_current_id(0); a=(u16*)(scenario_session+0xA0);
    a[0]=n; test=n<10; b=(u16*)(scenario_session+0xA4); if(test)a[1]=n;
    m=audio_channel_get_current_id(1); b[0]=m; if(m<1)b[1]=m;
    sound_stop_primary_effect_id(65535);
  }
 }
 fade_api[7]();
}
p[14]=0; dialogue_script_state.flag=1; dialogue_script_state.timer=0;
asset_reset_load_steps(); return 0;
}