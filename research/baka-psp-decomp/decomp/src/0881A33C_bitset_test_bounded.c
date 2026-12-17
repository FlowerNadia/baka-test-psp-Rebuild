s32 bitset_test_bounded(u8 *p, u16 a, u16 b) {
    if (a >= b) {
        return 0;
    }
    return (p[a >> 3] >> (a & 7)) & 1;
}