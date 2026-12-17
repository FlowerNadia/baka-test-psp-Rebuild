extern u8 board_group_records[128];
extern s32 board_group_tile_count(u8);
extern s32 board_tile_owner(u8);
extern s32 board_find_group_owner(u8);
extern s32 board_tile_level_cap(s32);
extern void board_set_tile_level(u8,s32,s32);
u8 *board_get_group_record(u8 a){if(a<7)return a*16+board_group_records;return board_group_records;}
u8 board_group_tile_at(u8 a,u8 b){if(b>=8)return board_get_group_record(a)[4];return (board_get_group_record(a)+b)[4];}
s32 board_count_owned_group_tiles(u8 a,u8 b){s32 n,i;u8 count=0;n=board_group_tile_count(b);for(i=0;i<n;i++){if(board_tile_owner((board_get_group_record(b)+i)[4])==a)count++;}return count;}
void board_update_group_tile_bonus(u8 a){s32 n=board_group_tile_count(a),v=0,i=0;if(board_find_group_owner(a)!=255){v=board_tile_level_cap(1);i=0;}for(;i<n;i++)board_set_tile_level((board_get_group_record(a)+i)[4],1,v);}
