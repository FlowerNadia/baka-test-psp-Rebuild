extern s32 board_group_tile_count(u8);
extern u8 board_group_tile_at(u8, u8);
extern s32 board_tile_owner(u8);
extern u8 board_sale_menu_state[];

void board_fill_sale_tiles(u8 kind) {
    u8 count = 0;
    u8 id = 0;
    s32 i = 0;
    s32 j = 0;
    for (i = 0; i < 7; i++) {
        s32 n = board_group_tile_count((u8)i);
        for (j = 0; j < n; j++) {
            id = board_group_tile_at((u8)i, (u8)j);
            if (board_tile_owner(id) == kind) {
                u8 *dst = board_sale_menu_state + count;
                count++;
                dst[0x14] = id;
            }
        }
    }
    board_sale_menu_state[4] = count;
}
