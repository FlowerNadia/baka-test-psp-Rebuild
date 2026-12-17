extern float D_08956EB0[];
u32 gmo_propagate_bone_scale(float *m, float *out, float *s, u32 flags, float *t, float *d, s32 mode) {
    float x, y, z;
    flags &= 0x7FFFFFFF;
    if (mode < 0) {
        float mx, my, mz;
        z = ((volatile float *)t)[2];
        x = ((volatile float *)t)[0];
        mx = ((volatile float *)m)[12];
        y = ((volatile float *)t)[1];
        my = ((volatile float *)m)[13];
        mz = ((volatile float *)m)[14];
        m[12] = mx * x;
        m[13] = my * y;
        m[14] = mz * z;
        flags |= 0x80000000;
    } else {
        x = y = z = D_08956EB0[1];
    }
    if (flags & 0x18) { x *= s[0]; y *= s[1]; z *= s[2]; flags |= 0x80000000; }
    if (mode & 0x10) {
        if (d[0] != 0.0f) x /= d[0];
        if (d[1] != 0.0f) y /= d[1];
        if (d[2] != 0.0f) z /= d[2];
    }
    out[0] = x; out[1] = y; out[2] = z;
    return flags;
}