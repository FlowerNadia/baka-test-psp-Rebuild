s32 board_tile_buyout_cost(s32);u8*board_tile_at(s32);s32 board_tile_owner(s32),board_tile_price(s32);s32*items_get_or_default(void*,s32);void board_player_set_cash(s32*,s32);extern u8 board_player_table[];
s32 board_can_afford_buyout(u8 a,s32*p){s32 x=*p;return x>=board_tile_buyout_cost(a);}
void board_sell_tile(u8 a){u8*p; s32*q,n;p=board_tile_at(a);n=board_tile_owner(a);q=items_get_or_default(board_player_table,n);n=*q;board_player_set_cash(q,n+board_tile_price(a));p[7]=255;}
s32 board_find_neighbor_slot(u8 a,u8 b){s32 i;for(i=0;i<4;i++){if(board_tile_at(a)[i+16]==b)return i&255;}return 0;}
u8 board_neighbor_at(u8 a,u8 b){return board_tile_at(a)[b+16];}