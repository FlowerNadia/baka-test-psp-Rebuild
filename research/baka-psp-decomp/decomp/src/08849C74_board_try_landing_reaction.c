extern struct {u8 pad[0x1B];u8 disabled;u8 pad2[0x2A];u8 current;} board_scene_state;
extern u8 board_player_table[];
extern const u8 D_0893D3C0[],D_0893D3CC[];
typedef struct Info6{u8 pad[9];u8 type;}Info6;
Info6*items_get_or_default(void*,u8);
u8 board_players_find_tile_opponent(void*,u8);
s32 board_players_character_on_tile(void*,s32,u8);
s32 board_tile_id(s32);
s32 board_current_player_is_cpu(void);
s32 board_reaction_try_begin(s32,s32,s32);
s32 board_try_landing_reaction(s32 arg){
s32 id=arg&255,kind,i;u8 other;
u8 current=board_scene_state.current;
kind=items_get_or_default(board_player_table,current)->type;
if(!board_scene_state.disabled){
if(board_tile_id(id)==6){
switch(kind){
case 0:case 1:case 2:case 3:case 4:case 6:case 7:case 8:
if(board_players_character_on_tile(board_player_table,id,D_0893D3C0[kind])){
if(board_reaction_try_begin(kind,44,board_current_player_is_cpu()))return 1;
}
break;
case 5:
for(i=0;i<6;i++){
if(board_players_character_on_tile(board_player_table,id,D_0893D3CC[i])){
if(board_reaction_try_begin(kind,44,board_current_player_is_cpu()))return 1;
}}
break;
}
}
other=board_players_find_tile_opponent(board_player_table,current);
if(other!=255){
s32 k=items_get_or_default(board_player_table,other)->type;
if(board_reaction_try_begin(kind,k&255,board_current_player_is_cpu()))return 1;
}
if(board_tile_id(id)==6 && board_reaction_try_begin(kind,43,board_current_player_is_cpu()))return 1;
}
return 0;
}