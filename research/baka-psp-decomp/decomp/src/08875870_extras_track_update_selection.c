typedef struct{u8 pad[0x17a];u8 a,b;u8 pad2[6];s16 result;} Menu;
extern Menu extras_menu_state;
extern void anim_counter_load_preset(void*,s32,s32);
extern s16 extras_track_row_index(u8,u8);
void extras_track_update_selection(s32 a){if(a&255)anim_counter_load_preset((u8*)&extras_menu_state+0x154,8,0);extras_menu_state.result=extras_track_row_index(extras_menu_state.a,extras_menu_state.b);}
extern void sprite_draw_tile_at(s32,s32,s16,s16,s32,s32,s16);
void extras_draw_track_title_row(s32 a,s16 b,s16 c,s32 d){s32 t=a&255,v;if(t>=10)v=0;else v=(t+1)*0x120000;sprite_draw_tile_at(3,v,b,c,65535,d,c);}
s32 is_gzip_magic(u8*p){s32 r=1;if(p[0]!=31)goto fail;if(p[1]==139){}else{fail:r=0;}return r;}