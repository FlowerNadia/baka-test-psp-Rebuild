typedef struct{u8 pad[0x612];u8 timer,mode;u8 tail[52];}UI;
extern UI extras_menu_state;
extern void sprite_draw_id_at(s32,s32,s32,s32,s32),sprite_draw_id_uv_offset_at(s32,s32,s32,s32,s32,s32);
void extras_blc_draw_arrows(s32 arg){
if(extras_menu_state.mode){s32 t=extras_menu_state.timer+1;extras_menu_state.timer=t;if((u8)t>=30){extras_menu_state.timer=0;extras_menu_state.mode=0;}}
sprite_draw_id_at(164,272,14,65535,arg);
sprite_draw_id_at(165,272,242,65535,arg);
sprite_draw_id_at(166,154,124,65535,arg);
sprite_draw_id_at(167,382,124,65535,arg);
switch(extras_menu_state.mode){
case 1:sprite_draw_id_uv_offset_at(164,32,272,14,65535,arg);break;
case 2:sprite_draw_id_uv_offset_at(165,32,272,242,65535,arg);break;
case 3:sprite_draw_id_uv_offset_at(166,48,154,124,65535,arg);break;
case 4:sprite_draw_id_uv_offset_at(167,48,382,124,65535,arg);break;
}}