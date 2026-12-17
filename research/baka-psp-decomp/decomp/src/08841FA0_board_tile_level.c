extern u8 *board_tile_at(s32);
u8 board_tile_level(u8 a,u8 b){s32 n=b;switch(n<4){default:return board_tile_at(a)[12+n];case 0:return 0;}}