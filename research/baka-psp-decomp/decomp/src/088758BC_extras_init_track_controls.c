extern s32 anim_counter_load_preset(void*,s32,s32),extras_track_update_selection(s32,s32),input_map_clear(void*),input_map_bind(void*,s32,s32,void(*)(void));
extern void extras_track_cursor_up(void),extras_track_cursor_down(void),extras_track_left_noop(void),extras_track_right_noop(void),extras_track_previous(void),extras_track_next(void),extras_track_confirm(void),extras_track_cancel(void);
extern s8 extras_menu_state[];
void extras_init_track_controls(void){void*p;anim_counter_load_preset(extras_menu_state+0x154,8,1);extras_menu_state[0x178]=0;extras_track_update_selection(1,1);p=extras_menu_state+0x56c;extras_menu_state[0x174]=0;input_map_clear(p);
input_map_bind(p,16,1,extras_track_cursor_up);
input_map_bind(p,64,1,extras_track_cursor_down);
input_map_bind(p,128,0,extras_track_left_noop);
input_map_bind(p,32,0,extras_track_right_noop);
input_map_bind(p,256,1,extras_track_previous);
input_map_bind(p,512,1,extras_track_next);
input_map_bind(p,8192,0,extras_track_confirm);
input_map_bind(p,16384,0,extras_track_cancel);
anim_counter_load_preset(extras_menu_state+0x270,9,1);
anim_counter_load_preset(extras_menu_state+0x288,10,1);
extras_menu_state[0x29c]=0;extras_menu_state[0x29d]=0;extras_menu_state[0x29e]=0;extras_menu_state[0x29f]=1;extras_menu_state[0x2a0]=0;
}