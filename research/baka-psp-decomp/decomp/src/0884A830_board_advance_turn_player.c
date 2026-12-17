typedef struct {u8 bytes[320];} UIState;extern UIState board_scene_state;
extern u8 board_player_table[];
extern s32 cursor_step_wrap(void*,s32,s32,s32);
extern s32 items_get_or_default(void*,u8);
extern u8 board_players_next_active(void*,u8);
extern void board_player_tick_effect(s32);extern void board_camera_pan_to_player(s32);
extern void board_event_overlay_clear(void);extern void board_event_overlay_begin(s32,s32,s32);extern s32 board_event_overlay_tick(void);
s32 board_decimal_digit_count(u32 n){s32 count=1;while(n>=10){n/=10;count++;}return count;}
s32 board_cpu_delay_elapsed(s32 n){return cursor_step_wrap(board_scene_state.bytes+0x36,1,n&255,1)==1;}
void board_advance_turn_player(void){board_player_tick_effect(items_get_or_default(board_player_table,board_scene_state.bytes[0x46]));board_scene_state.bytes[0x46]=board_players_next_active(board_player_table,board_scene_state.bytes[0x46]);board_scene_state.bytes[0x2b]=board_scene_state.bytes[0x46];board_camera_pan_to_player(items_get_or_default(board_player_table,board_scene_state.bytes[0x46]));}
s32 board_match_end_event_tick(void){switch(board_scene_state.bytes[0x30]){case 0:board_event_overlay_begin(4,0,0);board_scene_state.bytes[0x30]++;break;case 1:if(board_event_overlay_tick())board_scene_state.bytes[0x30]++;break;default:board_scene_state.bytes[0x30]=0;board_event_overlay_clear();return 1;}return 0;}