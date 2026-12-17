/* identical to extras_gallery_cancel (matched), with its names changed by decompdecomp */
extern void sound_play_rotating_effect(s32),extras_reset_carousel_animation(void),slot_record_clear(s32);
extern s32 extras_gallery_get_image_id(u8,s32,s32);
extern u16 extras_gallery_row_index(u8,u8);
extern void extras_begin_scroll(s32,s32,s32),extras_step_selection(void *,s32,s32),extras_gallery_update_selection(s32,s32),render_gallery_title_rows(void);
typedef struct {u8 pad[0x24];u8 f24,f25,f26,f27;u8 pad28[6];u16 v2e;u8 f30;} StateB;
extern StateB extras_menu_state;
s32 extras_cancel_character_preview(void){sound_play_rotating_effect(1);extras_reset_carousel_animation();return -2;}
s32 extras_gallery_confirm(void){extras_menu_state.v2e=extras_gallery_row_index(extras_menu_state.f26,extras_menu_state.f27);extras_menu_state.f25=0;if(extras_gallery_get_image_id(extras_menu_state.f30,extras_menu_state.v2e&255,0)<0x56){slot_record_clear(1);sound_play_rotating_effect(0);return -1;}sound_play_rotating_effect(3);return 0;}
s32 extras_gallery_cursor_down(void){extras_begin_scroll(1,0,12);extras_step_selection(&extras_menu_state.f27,20,1);sound_play_rotating_effect(2);extras_gallery_update_selection(0,0);render_gallery_title_rows();extras_menu_state.f24=0;return 0;}
s32 extras_gallery_cursor_up(void){extras_begin_scroll(-1,0,12);extras_step_selection(&extras_menu_state.f27,20,-1);sound_play_rotating_effect(2);extras_gallery_update_selection(0,0);render_gallery_title_rows();extras_menu_state.f24=0;return 0;}