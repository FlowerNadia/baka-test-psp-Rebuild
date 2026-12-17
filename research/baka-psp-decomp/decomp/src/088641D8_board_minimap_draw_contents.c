typedef struct {u8 pad[2];u8 kind;u8 pad3[9];s16 x,y;} Draw;
typedef struct {u8 pad[0x22];u8 mode;u8 p23[0x21];u8 count;u8 p45;u8 selected;u8 p47[0x61];u8 anim[16];} Global;
typedef struct {u8 pad[5];u8 id;} Item;
extern Global board_scene_state;extern u8 board_player_table[];
extern s32 board_tile_count(void);extern s32 board_tile_column(u8);extern s32 board_tile_row(u8);extern Item*items_get_or_default(void*,s32);
extern void board_minimap_draw_tile(Draw*,u8,s16,s16,s32);extern void board_minimap_draw_player(Draw*,u8,s16,s16,s32);
extern f32 board_motion_get_float_x(void*);extern f32 board_motion_get_float_y(void*);
extern void sprite_draw_id_at(s32,s16,s16,u16,s32);
void board_minimap_draw_contents(Draw *p,s16 x,s16 y,s32 color) {
 s32 i=0;
 for(;i<board_tile_count();i++) {
 u8 id=i; s16 px=x+board_tile_column(id)*4;
 s16 py=y+board_tile_row(id)*4;
 board_minimap_draw_tile(p,id,(s16)(px+p->x),(s16)(py+p->y),color);
 }
 if(p->kind<31) {
 for(s32 j=0;j<board_scene_state.count;j++) {
 if(j!=board_scene_state.selected) {
 s16 px=x+board_tile_column(items_get_or_default(board_player_table,j)->id)*4;
 s16 py=y+board_tile_row(items_get_or_default(board_player_table,j)->id)*4;
 board_minimap_draw_player(p,(u8)j,(s16)(px+p->x),(s16)(py+p->y),color);
 }
 }
 {s16 px=x+board_tile_column(items_get_or_default(board_player_table,board_scene_state.selected)->id)*4;
 s16 py=y+board_tile_row(items_get_or_default(board_player_table,board_scene_state.selected)->id)*4;
 board_minimap_draw_player(p,board_scene_state.selected,(s16)(px+p->x),(s16)(py+p->y),color);}
 }
 if(board_scene_state.mode) {
 s16 px=x+(s16)(s32)(board_motion_get_float_x(board_scene_state.anim)/24.0f)+6;
 s16 py=y+(s16)(s32)(board_motion_get_float_y(board_scene_state.anim)/12.0f)+7;
 sprite_draw_id_at(26,(s16)(px+p->x),(s16)(py+p->y),65535,color);
 }
}