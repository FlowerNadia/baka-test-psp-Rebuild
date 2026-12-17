typedef struct{f32 a,b;}FloatPair;extern FloatPair D_08956EC8,D_08956ED0,D_08956ED8,D_08956EE0;extern f32 sqrtf(f32);

f32 gmo_solve_bezier_time(f32 p0, f32 p1, f32 p2, f32 p3, f32 x) {
    f32 d, eps, s, b, a, disc, c, r, t;
    f32 mid;
    union {f32 f;u32 bits;} lo, hi, res;
    s32 i;

    d = p3 - p0;
    eps = d * 0.01f;
    if (eps < 0.0001f) eps = 0.0001f;
    hi.f = 1.0f;
    lo.f = 0.0f;
    i = 0;
loop:
    if ((!(-eps < d) || !(d < eps)) && ((s = ((p2 - p1) / d) - 0.3333333432674407958984375f, !(-0.01f < s)) || !(s < 0.01f))) {
        mid = (p0 + (p1 * 3.0f) + (p2 * 3.0f) + p3) * 0.125f;
        if (x < mid) {
            p3 = mid;
            p2 = (p1 + p2) * 0.5f;
            p1 = (p0 + p1) * 0.5f;
            hi.f = (lo.f + hi.f) * 0.5f;
            p2 = (p1 + p2) * 0.5f;
        } else {
            p0 = mid;
            p1 = (p1 + p2) * 0.5f;
            p2 = (p2 + p3) * 0.5f;
            lo.f = (lo.f + hi.f) * 0.5f;
            p1 = (p1 + p2) * 0.5f;
        }
        i += 1;
        d = p3 - p0;
        if (i < 8) goto loop;
    }
    b = (p1 - p0) * 3.0f;
    a = d - b;
    res.f = p0 - x;
    if (a == 0.0f) {
        if (b != 0.0f) {
            t = -res.f / b;
        } else {
            t = 0.5f;
        }
    } else {
        c = (b * b) - (a * 4.0f * res.f);
        if (c < 0.0f) c = 0.0f;
        r = sqrtf(c);
        c = r;
        if (!((a + b) < 0.0f)) goto ready;
        c = -r;
ready:;
        t = (c - b) / (2.0f * a);
    }
    return ((hi.f - lo.f) * t) + lo.f;
}
