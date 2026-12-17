s32 vec4_is_zero(const u32 *p)
{
    return ((p[0] | p[1] | p[2] | p[3]) & 0x7fffffff) == 0;
}
