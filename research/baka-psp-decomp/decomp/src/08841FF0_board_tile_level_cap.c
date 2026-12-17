extern u8 board_tile_level_caps[];

u8 board_tile_level_cap(s32 a) {
    s32 i = a & 255;
    if (i < 4) {
        s32 base = (s32)board_tile_level_caps;
        return *((u8 *)((i & 0xFFFFFFFF) + base));
    } else {
        return 0U;
    }
}