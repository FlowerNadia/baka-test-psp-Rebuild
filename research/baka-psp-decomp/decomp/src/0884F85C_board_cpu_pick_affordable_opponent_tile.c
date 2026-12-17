extern s32 board_tile_count(void),board_tile_kind(u8),board_cpu_balance_after_fee_reserve(u32*),board_tile_ownership_status(u32*,u8),board_cpu_score_property(u32*,u8,s32),board_tile_level_total(u8),board_player_sum_tile_levels(u32*);
extern u32 board_tile_price(u8);
typedef struct{u8 pad[4];u8 count;} Limit;
extern Limit *board_get_turn_info(void);
u8 board_cpu_pick_affordable_opponent_tile(u32 *a){
u8 best=255;s32 value=0,n=board_tile_count(),i;
for(i=0;i<n;i++){
if(board_tile_kind(i)==3&&board_cpu_balance_after_fee_reserve(a)>0){
u32 cost=board_tile_price(i);
if(board_tile_ownership_status(a,i)==0&&*a>=cost){
s32 current=board_cpu_score_property(a,i,3);
if(value<current){value=current;best=i;}
s32 k=board_tile_level_total(i);
u8 cap=board_get_turn_info()->count;
if(k>=cap-board_player_sum_tile_levels(a))return i;
}
}
}
return best;
}