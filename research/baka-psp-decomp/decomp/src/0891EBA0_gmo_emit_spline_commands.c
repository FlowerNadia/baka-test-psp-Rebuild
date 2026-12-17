void gmo_emit_spline_commands(u32 **ctx, u32 type, u32 prim, u32 count, u32 a, u32 b, u32 indices, u32 vertices) {
    u32 *p = *ctx;
    u32 hiI, loI, hiV, loV;

    *p++ = type | 0x12000000;
    hiI = (((indices >> 24) & 15) << 16) | 0x10000000;
    indices = indices & 0xFFFFFF;
    loI = indices | 0x02000000;
    hiV = (((vertices >> 24) & 15) << 16) | 0x10000000;
    vertices = vertices & 0xFFFFFF;
    loV = vertices | 0x01000000;
    *ctx = p + 4;
    p[2] = hiV;
    p[3] = loV;
    p[0] = hiI;
    p[1] = loI;
    if (__builtin_expect((type & 0x1800) == 0, 0)) {
        *ctx = p + 7;
        p[5] = 0;
        p[6] = 0;
        p[4] = 0;
    } else {
        typedef u32 Command __attribute__((__may_alias__));
        Command *cmd = p;
        cmd[4] = 0x04030001;
        cmd[5] = hiI;
        cmd[6] = loI;
        *ctx = p + 7;

    }
    {
        u32 *out = *ctx;
        *out++ = (b << 18) | (a << 16) | (count << 8) | prim | 0x06000000;
        *ctx = out;
    }
}
