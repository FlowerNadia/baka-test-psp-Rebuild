extern u32 *gmo_command_cursor;

u32 *emit_ge_prim(u32 a, u32 b) {
    u32 *st = (u32 *)((u8 *)&gmo_command_cursor - 8);
    u32 *ret;
    if (st[3] < st[2] + 0x18) {
        st[3] = 0;
        ret = 0;
    } else {
        u32 *p = gmo_command_cursor;
        u32 hi;
        *p++ = 0x12000180;
        hi = (((a >> 24) & 0xF) << 16) | 0x10000000;
        a &= 0x00FFFFFF;
        p[0] = hi;
        p[1] = a | 0x01000000;
        p[2] = b | 0x07000000;
        gmo_command_cursor = p + 5;
        p[4] = 0;
        p[3] = 0;
        ret = p + 5;
    }
    return ret;
}
