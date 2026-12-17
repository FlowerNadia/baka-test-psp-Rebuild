s32 board_tile_id(u8);
s32 board_collect_entity_neighbors(void*);
s32 board_player_get_checkpoint(void*,s32);
s32 board_player_is_on_checkpoint(void*);
s32 board_player_has_completed_lap(void*);
s32 board_step_voice_break_required(s32 unused, void *p) {
 s32 n=board_tile_id(((u8*)p)[5]);
 if(board_collect_entity_neighbors(p)>=2) return 1;
 if(board_player_is_on_checkpoint(p)!=0) {
  if(board_player_get_checkpoint(p,(u8)(n-1))==0) return 1;
 }
 if(board_player_has_completed_lap(p)!=0) return 1;
 if(n==7 || n==8) {
  if(board_collect_entity_neighbors(p)==0) return 1;
 }
 return 0;
}