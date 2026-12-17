extern s32 board_tile_count(void);
extern u8 board_tile_owner(u8), board_tile_level_total(u8), board_tile_group(u8), board_find_group_owner(u8);
u8 board_cpu_pick_sale_tile(u8 a) {
    u8 score = 0;
    u8 best = 255;
    u8 result = 255;
    s32 i;
    for (i = 0; i < board_tile_count(); i++) {
        if (board_tile_owner(i) == a) {
            score = board_tile_level_total(i);
            if (board_find_group_owner(board_tile_group(i)) == a) {
                score += 10;
            }
            if (score < best) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}
