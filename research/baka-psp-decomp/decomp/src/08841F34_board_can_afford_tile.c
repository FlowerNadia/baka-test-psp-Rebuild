extern u16 board_tile_price(u8);
extern s32 *items_get_or_default(void *, u8);
extern u8 board_player_table[];

s32 board_can_afford_tile(u8 a, u8 b) {
    if (*items_get_or_default(board_player_table, b) >= board_tile_price(a)) {
        return 1;
    }
    return 0;
}