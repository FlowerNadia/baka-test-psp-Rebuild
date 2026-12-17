extern u8 board_player_table[];
typedef struct {u8 pad[16];s32 value;} StateValue;
typedef struct {u32 a,b,c,d,e;f32 x,y;u32 f,g,h;} Info;
extern Info *items_get_or_default(void*,s32);
extern s32 blc_entry_has_anim_result(s32),board_camera_pan_tick(void),board_get_focus_player(void);
extern void board_set_focus_player(s32),board_camera_pan_to_player(void*),board_player_set_visual_state(void*,s32),board_player_set_battle_points(void*,s32);
s32 board_round_event_lose_points_tick(u8 *p){
Info r=*items_get_or_default(board_player_table,p[2]);
switch(p[7]){
case 0:
board_camera_pan_to_player(&r);board_set_focus_player(p[2]);p[9]=((u8*)items_get_or_default(board_player_table,p[2]))[9];
p[0x2b5]=((u8*)items_get_or_default(board_player_table,p[2]))[0x1c];p[7]=1;break;
case 1:if(board_camera_pan_tick())p[7]=2;break;
case 2:if(++p[8]>=30){p[8]=0;p[7]=3;}break;
case 3:board_player_set_visual_state(items_get_or_default(board_player_table,board_get_focus_player()),4);p[7]=4;break;
case 4:if(blc_entry_has_anim_result(board_get_focus_player()))p[7]=5;break;
case 5:{Info* first=items_get_or_default(board_player_table,p[2]);Info* second=items_get_or_default(board_player_table,p[2]);board_player_set_battle_points(first,(*(u16*)((u8*)second+10)-((StateValue*)p)->value)&65535);p[7]=6;break;}
case 6:board_player_set_visual_state(items_get_or_default(board_player_table,board_get_focus_player()),p[0x2b5]);p[7]=0;return 1;
}
return 0;
}