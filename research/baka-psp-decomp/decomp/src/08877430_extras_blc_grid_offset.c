extern void input_map_init(void*);
void *spin_forever_92f918(void *p){for(;;){}input_map_init(p);return p;}
s32 extras_blc_grid_offset(s32 a,s32 b){ b &=255; a &=255; return (b*9+a)&65535; }
extern u8 extras_menu_state[];
extern u16 track_slot_values[];
extern s32 sound_play_rotating_effect(s32);
s32 extras_track_confirm(void){u8 *p=extras_menu_state+0x154; if(track_slot_values[*(u16*)(p+0x2e)]<10){sound_play_rotating_effect(0);return -1;}sound_play_rotating_effect(3);return 0;}
extern s32 extras_step_selection(void*,s32,s32);
extern s32 extras_begin_scroll(s32,s32,s32,void*);
extern s32 extras_track_update_selection(s32,s32);
extern s32 render_track_title_rows(void);
s32 extras_track_cursor_down(void){u8 *p=extras_menu_state+0x154;extras_begin_scroll(1,1,12,extras_menu_state);extras_step_selection(p+0x27,10,1);p[0x24]=1;extras_track_update_selection(0,0);render_track_title_rows();sound_play_rotating_effect(2);return 0;}