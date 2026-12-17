void quad_set_centered_x_and_y(f32 *p, u16 w, u16 h, f32 z) {
    s32 a = w;
    f32 l = (f32)(-a >> 1) * 0.152f;
    p[15] = l;
    p[6] = l;
    f32 r = (f32)(a >> 1) * 0.152f;
    p[33] = r;
    p[24] = r;
    p[16] = z;
    p[7] = z;
    p[34] = z;
    p[25] = z;
}
