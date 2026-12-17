s32 board_is_forward_neighbor(s32 a, s32 b) {
    u8 x = a, y = b;
    if (x >= 64) {
        goto fail;
    }
    if (x == y) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}