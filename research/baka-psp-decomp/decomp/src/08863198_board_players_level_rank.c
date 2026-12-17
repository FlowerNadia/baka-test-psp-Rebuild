extern s32 board_player_sum_tile_levels(s32*);
extern s32 *items_get_or_default(u8*,s32);
u8 board_players_level_rank(u8 *p,u8 id,u8 tie){
 s32 score=board_player_sum_tile_levels(items_get_or_default(p,id));
 s32 i;u8 rank=0;
 for(i=0;i<*p;i++){
 if(id==i)continue;
 if(tie){
 if(score<board_player_sum_tile_levels(items_get_or_default(p,i)))rank++;
 else if(board_player_sum_tile_levels(items_get_or_default(p,i))==score){
 s32 a=*items_get_or_default(p,id);
 if(a<*items_get_or_default(p,i))rank++;
 else {a=*items_get_or_default(p,i);
 if(a==*items_get_or_default(p,id)&&i<id)rank++;
 }
 }
 }else if(score<board_player_sum_tile_levels(items_get_or_default(p,i)))rank++;
 }return rank;
}