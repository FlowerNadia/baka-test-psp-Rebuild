typedef struct {u8 pad[6];u8 mode;} Filter42;
typedef struct {u8 pad[0x46];u8 id;} Global42;
extern Global42 board_scene_state;
extern u8 board_player_table[];
extern s32 board_tile_count(void),board_tile_kind(s32),board_tile_owner(s32),board_tile_price(s32);
extern s32 *items_get_or_default(void*,u8);
extern s32 board_tile_ownership_status(s32*,s32),board_tile_level(s32,u8),board_tile_level_cap(u8);
u8 board_picker_accepts_tile(Filter42*arg0,u8 arg1){
s32 id=arg1;
s32 state;u8 player;
if(id<board_tile_count()){
state=board_tile_kind(id);
player=board_scene_state.id;
switch(arg0->mode){
case 0:return 1;
case 1:if(state==3)return 1;break;
case 2:if(state==3 && board_tile_owner(id)==player)return 1;break;
case 3:if(state==3 && board_tile_owner(id)!=player)return 1;break;
case 4:if(state==1)return 1;break;
case 5:if(state==3 && board_tile_ownership_status(items_get_or_default(board_player_table,player),id)==0){s32 n=*items_get_or_default(board_player_table,player);if(n>=board_tile_price(id))return 1;}break;
case 6:{s32 n=board_tile_level(id,3);if(state==3 && n<board_tile_level_cap(3) && board_tile_ownership_status(items_get_or_default(board_player_table,player),id)==2)return 1;break;}
default:return 1;
}
}return 0;
}