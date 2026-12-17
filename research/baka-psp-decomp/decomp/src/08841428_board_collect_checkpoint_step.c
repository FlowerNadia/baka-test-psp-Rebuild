typedef struct {u8 pad[5];u8 id;} Item414;
typedef struct {u8 pad[16];u8 count;u8 tail[3];} Rec414;
typedef struct {u8 pad[30];u8 phase;u8 pad2[93];s32 handle;} State414;
extern State414 board_scene_state;
extern Rec414 board_map_data[];
extern u8 board_player_table[];
extern Item414 *items_get_or_default(void*,s32);
extern s32 board_tile_id(s32);
extern s32 board_player_get_checkpoint(void*,s32);
extern void board_info_panel_set_visible(s32,s32);
extern void board_player_mark_current_checkpoint(void*);
extern void board_event_overlay_clear(void);
extern s32 board_event_overlay_step(s32,s32,s32);
s32 board_collect_checkpoint_step(s32 arg0) {
 Item414 *p=items_get_or_default(board_player_table,(u8)arg0);
 u8 n=board_map_data[p->id].count-1;
 switch(board_scene_state.phase) {
 case 1:
  if(board_event_overlay_step(1,0,n)==0) break;
  board_scene_state.phase++;
  break;
 case 0:
  if(board_player_get_checkpoint(p,(u8)(board_tile_id(p->id)-1))!=0) return 1;
  {
   board_info_panel_set_visible(board_scene_state.handle,0);
   board_player_mark_current_checkpoint(p);
   board_scene_state.phase++;
  }
  break;
 default:
  board_info_panel_set_visible(board_scene_state.handle,1);
  board_event_overlay_clear();
  board_scene_state.phase=0;
  return 1;
 }
 return 0;
}