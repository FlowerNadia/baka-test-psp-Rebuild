u32 *clear_vec3_sign_bits(u32 *out, const u32 *in)
{
    u32 x = in[0], y = in[1], z = in[2];
    out[0] = x & 0x7fffffff;
    out[1] = y & 0x7fffffff;
    out[2] = z & 0x7fffffff;
    return out;
}
