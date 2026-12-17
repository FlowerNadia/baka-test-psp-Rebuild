extern s32 anim_counter_load_preset(void*,s32,s32),extras_ending_update_selection(s32,s32),input_map_clear(void*),input_map_bind(void*,s32,s32,void(*)(void));
extern void extras_ending_cursor_up(void),extras_ending_cursor_down(void),extras_ending_left_refresh(void),extras_ending_right_refresh(void),extras_ending_l_trigger_noop(void),extras_ending_r_trigger_noop(void),extras_ending_confirm(void),extras_ending_cancel(void);
extern s32 extras_menu_state;
void extras_init_ending_controls(void){void*p;anim_counter_load_preset((u8*)&extras_menu_state+0x2a8,8,1);*((u8*)&extras_menu_state+0x2cc)=0;extras_ending_update_selection(1,1);p=(u8*)&extras_menu_state+1388;*((u8*)&extras_menu_state+0x2c8)=0;input_map_clear(p);
input_map_bind(p,16,1,extras_ending_cursor_up);
input_map_bind(p,64,1,extras_ending_cursor_down);
input_map_bind(p,128,1,extras_ending_left_refresh);
input_map_bind(p,32,1,extras_ending_right_refresh);
input_map_bind(p,256,1,extras_ending_l_trigger_noop);
input_map_bind(p,512,1,extras_ending_r_trigger_noop);
input_map_bind(p,8192,0,extras_ending_confirm);
input_map_bind(p,16384,0,extras_ending_cancel);}