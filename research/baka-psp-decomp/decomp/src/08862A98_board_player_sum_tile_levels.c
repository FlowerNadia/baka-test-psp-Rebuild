typedef struct{u8 pad[5];u8 id;u8 pad6;u8 kind;u8 rest[22];u8 group;}Entity;
extern s32 board_tile_kind(s32);extern void board_player_set_visual_state(Entity*,s32);extern s32 board_tile_count(void);extern s32 board_tile_owner(u8);extern s32 board_tile_level_total(u8);extern s32 board_tile_price(u8);
s32 board_player_is_on_checkpoint(Entity*p){if(board_tile_kind(p->id)==1)return 1;return 0;}
void board_player_set_direction_pose(Entity*p){s32 k=p->kind;if(k==0||k==3){board_player_set_visual_state(p,2);return;}board_player_set_visual_state(p,1);}
s32 board_player_sum_tile_levels(Entity*p){s32 n,i;u8 sum=0;n=board_tile_count();for(i=0;i<n;i++){if(board_tile_owner((u8)i)==p->group)sum+=board_tile_level_total((u8)i);}return sum;}
s32 board_player_sum_tile_prices(Entity*p){s32 n,i,sum=0;n=board_tile_count();for(i=0;i<n;i++){if(board_tile_owner((u8)i)==p->group)sum+=board_tile_price((u8)i);}return sum;}