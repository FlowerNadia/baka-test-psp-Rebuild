extern s32 anim_counter_load_preset(void*,s32,s32),extras_gallery_update_selection(s32,s32),input_map_clear(void*),input_map_bind(void*,s32,s32,void(*)(void));
extern void extras_gallery_cursor_up(void),extras_gallery_cursor_down(void),extras_gallery_left_noop(void),extras_gallery_right_noop(void),extras_gallery_l_trigger_noop(void),extras_gallery_r_trigger_noop(void),extras_gallery_confirm(void),extras_gallery_cancel(void);
extern s32 extras_menu_state;
void extras_init_gallery_controls(void){void*p;anim_counter_load_preset(&extras_menu_state,8,1);*((u8*)&extras_menu_state+36)=0;extras_gallery_update_selection(1,1);p=(u8*)&extras_menu_state+1388;*((u8*)&extras_menu_state+32)=0;input_map_clear(p);
input_map_bind(p,16,1,extras_gallery_cursor_up);
input_map_bind(p,64,1,extras_gallery_cursor_down);
input_map_bind(p,128,1,extras_gallery_left_noop);
input_map_bind(p,32,1,extras_gallery_right_noop);
input_map_bind(p,256,1,extras_gallery_l_trigger_noop);
input_map_bind(p,512,1,extras_gallery_r_trigger_noop);
input_map_bind(p,8192,0,extras_gallery_confirm);
input_map_bind(p,16384,0,extras_gallery_cancel);
}