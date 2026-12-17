extern u8 board_player_table[];
s32 board_count_group_tiles_not_owned(s32,s32); s32 board_tile_owner(s32); s32 board_tile_buyout_cost(s32); s32 board_can_afford_buyout(s32,s32*);
s32 board_tile_level_total(s32);s32 board_tile_group(s32);void *board_get_turn_info(void);s32 board_cpu_score_property(s32*,s32,s32);s32 board_cpu_mean_property_price(void);s32 board_player_sum_tile_levels(s32*);s32 *items_get_or_default(void*,s32);s32 board_players_level_rank(void*,s32,s32);
s32 board_cpu_should_buy_out_tile(u8 id,u8 who){
s32 v,n,a,b,ok;u8 r;
if(*((u8*)items_get_or_default(board_player_table,id)+12)==8)goto fail;
if(!board_can_afford_buyout(who,items_get_or_default(board_player_table,id)))goto fail;
v=*items_get_or_default(board_player_table,id)/3;
ok=v<board_tile_buyout_cost(who);r=1;if(ok){
a=board_player_sum_tile_levels(items_get_or_default(board_player_table,id));a+=board_tile_level_total(who);
if(a<*((u8*)board_get_turn_info()+4)){
if(board_count_group_tiles_not_owned(id,board_tile_group(who))!=1){
a=board_players_level_rank(board_player_table,id,1);
b=board_players_level_rank(board_player_table,board_tile_owner(who),1);
if(a&&a<b)goto fail;
n=board_cpu_score_property(items_get_or_default(board_player_table,id),who,1);
if(n<12){if(n<3)goto fail;v=*items_get_or_default(board_player_table,id);if(v<board_cpu_mean_property_price()){fail:return 0;}}
}}}return r;
}