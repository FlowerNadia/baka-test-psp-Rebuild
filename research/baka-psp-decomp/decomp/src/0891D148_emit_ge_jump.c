extern u32 *gmo_command_cursor;

void emit_ge_jump(u32 a) {
    u32 *st = (u32 *)((char *)&gmo_command_cursor - 8);
    u32 *p;
    u32 hi;
    if (st[3] < st[2] + 8) {
        st[3] = 0;
        return;
    }
    p = gmo_command_cursor;
    hi = (__builtin_allegrex_ext(a, 24, 4) << 16) | 0x10000000;
    a &= 0x00ffffff;
    *p++ = hi;
    gmo_command_cursor = p + 1;
    *p = a | 0x0A000000;
}
