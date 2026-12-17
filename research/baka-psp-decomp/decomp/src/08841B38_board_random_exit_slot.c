typedef struct {s16 x,y;} Pair16;
extern void board_get_grid_by_tile_id(s32,s16*,s16*);
Pair16 board_grid_pair_by_tile_id(s32 a){s16 x=0,y=0;Pair16 p;board_get_grid_by_tile_id(a&255,&x,&y);p.x=x;p.y=y;return p;}
extern struct{u8 pad[48];u8 state;u8 rest[271];} board_scene_state;
extern void board_event_overlay_begin(s32,s32,s32),board_event_overlay_clear(void);
extern s32 board_event_overlay_tick(void);
s32 board_event_overlay_step(s32 a,s32 b,s32 c){s32 x=a&255;c&=255;switch(board_scene_state.state){case 0:board_event_overlay_begin(x,b&255,c);board_scene_state.state++;break;case 1:if(board_event_overlay_tick())board_scene_state.state++;break;default:board_event_overlay_clear();board_scene_state.state=0;return 1;}return 0;}
extern s32 board_collect_neighbors(s32,s32,u8*),board_find_neighbor_slot(s32,s32);
extern struct {u8 p[20];void(*seed)(s32);s32(*choose)(s32);u8 pad[52];s32(*random)(void);u8 tail[24];} D_0893C00C;
s32 board_random_exit_slot(s32 a,s32 b){u8 list[4];s32 x=a&255;s32 n=board_collect_neighbors(x,b&255,list);if(n>0){D_0893C00C.seed(D_0893C00C.random());return board_find_neighbor_slot(x,list[D_0893C00C.choose(n)]);}return 255;}
extern s32 board_tile_fee(s32),board_tile_owner(s32);
extern void board_player_set_cash(s32*,s32);
extern s32*items_get_or_default(void*,s32);
extern u8 board_player_table[];
void board_pay_tile_fee(u8 a,u8 b){s32 v=board_tile_fee(a);s32*p=items_get_or_default(board_player_table,b);s32*q=items_get_or_default(board_player_table,board_tile_owner(a));board_player_set_cash(p,*p-v);board_player_set_cash(q,*q+v);}