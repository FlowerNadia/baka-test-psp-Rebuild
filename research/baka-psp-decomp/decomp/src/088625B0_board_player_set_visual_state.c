typedef struct { u8 pad[5]; u8 current,previous; u8 pad7[21]; u8 state,pad1D,id; } Entity;
extern s32 board_collect_neighbors(u8,u8,s32*);
extern void board_player_snap_to_tile(Entity*);
extern void blc_entry_reset_animation(u8,Entity*);
extern s32 board_checkpoint_count(void);
extern s32 board_find_tile_by_id(u8);
extern s32 board_player_get_checkpoint(Entity*,u8);
void board_collect_entity_neighbors(Entity *p) { s32 output; board_collect_neighbors(p->current,p->previous,&output); }
void board_player_relocate(Entity *p,u8 state) { p->previous=p->current; p->current=state; board_player_snap_to_tile(p); }
void board_player_set_visual_state(Entity *p,s32 state) { if(p->state!=state) { p->state=state; blc_entry_reset_animation(p->id,p); } }
s32 board_player_next_checkpoint_tile(Entity *p) { s32 i=0; while(i<board_checkpoint_count()) { if(!board_player_get_checkpoint(p,i)) { s32 r=board_find_tile_by_id((u8)(i+1)); if(r!=255) return r; } i++; } return board_find_tile_by_id(0); }