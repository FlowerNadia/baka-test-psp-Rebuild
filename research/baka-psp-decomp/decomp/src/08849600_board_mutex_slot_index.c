s32 board_mutex_slot_index(u8 a) {
    if ((s8)a >= 0) {
        return 0;
    }
    return a;
}