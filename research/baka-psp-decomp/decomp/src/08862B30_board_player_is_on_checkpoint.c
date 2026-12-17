extern u8 board_tile_kind(u8);
_Bool board_player_is_on_checkpoint(u8 *p) {
    if (board_tile_kind(p[5]) == 1) {
        return 1;
    }
    return 0;
}