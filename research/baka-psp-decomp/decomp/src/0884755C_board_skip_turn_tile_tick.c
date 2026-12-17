extern u8 board_player_table[],board_scene_state[];
void*items_get_or_default(void*,s32);
void board_event_overlay_clear(void),board_event_overlay_begin(s32,s32,s32),board_player_update_flags(void*,s32,s32);
s32 board_event_overlay_tick(void);void memset(void*,s32,u32);
s32 board_skip_turn_tile_tick(void){u8*p=board_scene_state;s32 index=p[0x46];p+=0x9c;void*item=items_get_or_default(board_player_table,index);switch(p[0]){case 0:board_event_overlay_begin(2,0,0);p[1]=1;p[0]++;break;case 1:if(board_event_overlay_tick()){p[0]++;board_player_update_flags(item,2,1);}break;default:board_event_overlay_clear();memset(p,0,4);return 1;}return 0;}