extern u8 board_tile_level_caps[];extern u8 *board_tile_at(u8);
u8 board_tile_level_cap(u8 n){if(n<4)return board_tile_level_caps[n];return 0;}
u8 board_tile_level(u8 a,u8 b){if(b<4)return board_tile_at(a)[b+12];return 0;}
void board_set_tile_level(u8 a,u8 b,u8 c){if(b<4){u8 n=board_tile_level_caps[b];if(n<c)board_tile_at(a)[b+12]=n;else board_tile_at(a)[b+12]=c;}}
u8 board_tile_level_total(u8 a){u8 total=0;s32 i=0;do{total+=board_tile_level(a,(u8)i);i++;}while(i<4);return total;}