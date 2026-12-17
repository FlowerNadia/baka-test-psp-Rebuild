s32 title_load_step(void);
void input_map_clear(void *);
void input_map_bind(void *,s32,s32,void (*)(void));
extern u8 options_scene_state[];
extern void (*scene_api[])(void);
void options_row_up(void); void options_row_down(void); void options_cancel(void); void options_enter_voice_sublist(void); void options_adjust_selected_row(void);
void options_setup_controls_tick(void) {
 if(title_load_step()) {
 options_scene_state[0xB0]=1;
 input_map_clear(options_scene_state);
 input_map_bind(options_scene_state,0x2000,0,options_enter_voice_sublist);
 input_map_bind(options_scene_state,0x4000,0,options_cancel);
 input_map_bind(options_scene_state,0x10,1,options_row_up);
 input_map_bind(options_scene_state,0x40,1,options_row_down);
 input_map_bind(options_scene_state,0x80,0,options_adjust_selected_row);
 input_map_bind(options_scene_state,0x20,0,options_adjust_selected_row);
 scene_api[8]();
 }
}