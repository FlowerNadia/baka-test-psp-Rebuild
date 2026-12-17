typedef struct {u8 bytes[320];} UIState;extern UIState board_scene_state;
extern u8 board_player_table[];
extern s32 cursor_step_wrap(void*,s32,s32,s32);
extern s32 items_get_or_default(void*,u8);
extern u8 board_players_next_active(void*,u8);
extern void board_player_tick_effect(s32);extern void board_camera_pan_to_player(s32);
extern void board_event_overlay_clear(void);extern void board_event_overlay_begin(s32,s32,s32);extern s32 board_event_overlay_tick(void);
s32 board_cpu_delay_elapsed(s32 n){s32 x=n&255;return cursor_step_wrap(board_scene_state.bytes+0x36,1,x,1)==1;}