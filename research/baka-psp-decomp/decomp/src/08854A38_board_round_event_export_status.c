void board_round_event_export_status(u8 *a, u8 *b) {
    u8 *p = a + 0x2BC;
    s8 x = (s8)p[0], y = (s8)p[1], z = (s8)p[2];
    s32 w = p[3];
    b[0] = x;
    b[1] = y;
    b[2] = z;
    w = (w << 24) >> 24;
    b[3] = w;
}
