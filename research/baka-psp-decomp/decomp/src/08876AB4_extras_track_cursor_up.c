extern u8 extras_menu_state[];
extern void sound_play_rotating_effect(s32),extras_step_selection(void*,s32,s32),extras_begin_scroll(s32,s32,s32,void*),render_track_title_rows(void),anim_counter_load_preset(void*,s32,s32);
extern s16 extras_track_row_index(u8,u8);
extern void sprite_draw_tile_at(s32,s32,s16,s16,s32,s32);
void extras_track_update_selection(s32 a,s32 b){if(a&255)anim_counter_load_preset(extras_menu_state+0x154,8,0);*(s16*)(extras_menu_state+0x182)=extras_track_row_index(extras_menu_state[0x17a],extras_menu_state[0x17b]);}
s32 extras_track_cursor_up(void){u8*p=extras_menu_state+0x154;extras_begin_scroll(-1,1,12,extras_menu_state);extras_step_selection(p+0x27,10,-1);p[0x24]=1;extras_track_update_selection(0,0);render_track_title_rows();sound_play_rotating_effect(2);return 0;}
void extras_draw_track_title_row(s32 a,s16 b,s16 c,s32 d){s32 v=a&255;if(v>=10)v=0;else v=(v+1)*0x120000;sprite_draw_tile_at(3,v,b,c,65535,d);}
s32 is_gzip_magic(u8*p){s32 r=1;if(p[0]!=31)goto fail;if(p[1]==139){}else{fail:r=0;}return r;}