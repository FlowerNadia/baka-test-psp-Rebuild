extern char D_00FFFFFF;extern struct {char pad[248];u8 active,timer,up,down;} options_scene_state;
void solid_rect_begin(s32,s32);void solid_rect_draw_xywh(s32,s32,s32,s32,s32);void options_draw_row_background(u8,s32,s16,s16,s32);
void sprite_draw_id_uv_offset_at(s32,s32,s32,s32,s32,s32);void sprite_draw_id_at(s32,s32,s32,s32,s32);void options_draw_switches(s32);void options_sublist_draw(s32);
void options_draw_voice_overlay(s32 arg){
s32 alpha=arg&65535,color,t,i,full; s16 y,x;
if(alpha){
color=(alpha<<24)|(s32)&D_00FFFFFF;
t=((alpha*165/255)&255)<<24;
full=65535;solid_rect_begin(t|(s32)&D_00FFFFFF,full);
solid_rect_draw_xywh(0,0,480,272,6);
x=64;y=14;i=0;do{options_draw_row_background(i&255,1,x,y,color);y+=28;i++;}while(i<9);
sprite_draw_id_uv_offset_at(22,0x100000,92,128,full,color);
sprite_draw_id_uv_offset_at(29,0x100000,130,128,full,color);
sprite_draw_id_at(62,408,128,full,color);
sprite_draw_id_uv_offset_at(44,0xC0000,420,130,full,color);
if(options_scene_state.active){s32 v=options_scene_state.timer+1;options_scene_state.timer=v;if((v&255)>=30){options_scene_state.timer=0;options_scene_state.active=0;options_scene_state.up=0;options_scene_state.down=0;}}
sprite_draw_id_at(((options_scene_state.up==0)+76)&65535,282,18,full,color);
sprite_draw_id_at(((options_scene_state.down==0)+78)&65535,282,242,full,color);
options_draw_switches(alpha);options_sublist_draw(alpha);
}}