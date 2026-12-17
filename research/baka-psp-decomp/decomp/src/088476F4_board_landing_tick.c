typedef struct {u8 b[0x128]; s32 v;} State;
extern State board_scene_state;
extern u8 board_player_table[];
u32 board_tile_id(u8); s32 board_collect_checkpoint_step(u8); void board_award_lap_bonus_step(u8);
s32 board_property_event_tick(void),board_skip_turn_tile_tick(void),board_tile_event_12_tick(void);
u8 *board_get_card_record(s32);
s32 card_draw_tick_with_fast_forward(s32,u8);
void board_player_update_flags(void*,s32,s32); void board_player_set_card(void*,s32);
s32 board_player_has_completed_lap(void*); void *items_get_or_default(void*,u8);
s32 board_landing_tick(void) {
u32 raw=board_tile_id(board_scene_state.b[0x80]);
u8 index=board_scene_state.b[0x46];
u32 state=raw;
void *p=items_get_or_default(board_player_table,index);
s32 result;
s32 id;
u8 *entry;
switch(state) {
case 0: if(board_player_has_completed_lap(p)) {board_award_lap_bonus_step(board_scene_state.b[0x46]); goto zero;} return 1;
case 1: case 2: case 3: case 4: return board_collect_checkpoint_step(board_scene_state.b[0x46]);
case 5: id=card_draw_tick_with_fast_forward(board_scene_state.v,board_scene_state.b[0x46]); if(id==255) goto zero;
entry=board_get_card_record(id); result=1;
if(entry[2]==1) board_player_set_card(p,id); else board_scene_state.b[0x1b]=result;
return result;
case 6: if(board_skip_turn_tile_tick()) return 1; goto zero;
case 7: case 8: return 1;
case 9: if(board_tile_event_12_tick()) {board_player_update_flags(p,16,1); return 1;} goto zero;
default: return board_property_event_tick();
zero: return 0;
}
}