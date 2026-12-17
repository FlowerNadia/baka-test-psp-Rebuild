void gmo_apply_scaled_pivot(f32 *m, f32 *s, f32 *t, f32 *u) {
    f32 a = s[0] * t[0];
    f32 b = s[1] * t[1];
    f32 c = s[2] * t[2];
    f32 x = s[0] * u[0] - m[0] * a - m[4] * b - m[8] * c;
    f32 y = s[1] * u[1] - m[1] * a - m[5] * b - m[9] * c;
    f32 z = s[2] * u[2] - m[2] * a - m[6] * b - m[10] * c;
    m[12] += x;
    m[13] += y;
    m[14] += z;
}