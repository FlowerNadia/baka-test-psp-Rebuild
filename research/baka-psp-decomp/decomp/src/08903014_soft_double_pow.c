typedef union { f64 d; struct { u32 lo; s32 hi; } w; } DB;
extern f64 math_abs_f64(f64);
extern f64 math_sqrt_core_f64(f64);
extern f64 math_scalbn_f64(f64, s32);

const f64 D_089553D0[2] = { 1.0, 1.5 };
const f64 D_089553E0[2] = { 0.0, 5.84962487220764160156e-01 };
const f64 D_089553F0[2] = { 0.0, 1.35003920212974897128e-08 };
const f64 D_08955400 = 0.0;
const f64 D_08955408 = 1.0;
const f64 D_08955410 = 2.0;
const f64 D_08955418 = 9007199254740992.0;
const f64 D_08955420 = 1.0e300;
const f64 D_08955428 = 1.0e-300;
const f64 D_08955430 = 5.99999999999994648725e-01;
const f64 D_08955438 = 4.28571428578550184252e-01;
const f64 D_08955440 = 3.33333329818377432918e-01;
const f64 D_08955448 = 2.72728123808534006489e-01;
const f64 D_08955450 = 2.30660745775561754067e-01;
const f64 D_08955458 = 2.06975017800338417784e-01;
const f64 D_08955460 = 1.66666666666666019037e-01;
const f64 D_08955468 = -2.77777777770155933842e-03;
const f64 D_08955470 = 6.61375632143793436117e-05;
const f64 D_08955478 = -1.65339022054652515390e-06;
const f64 D_08955480 = 4.13813679705723846039e-08;
const f64 D_08955488 = 6.93147180559945286227e-01;
const f64 D_08955490 = 6.93147182464599609375e-01;
const f64 D_08955498 = -1.90465429995776804525e-09;
const f64 D_089554A0 = 8.0085662595372944372e-0017;
const f64 D_089554A8 = 9.61796693925975554329e-01;
const f64 D_089554B0 = 9.61796700954437255859e-01;
const f64 D_089554B8 = -7.02846165095275826516e-09;
const f64 D_089554C0 = 1.44269504088896338700e+00;
const f64 D_089554C8 = 1.44269502162933349609e+00;
const f64 D_089554D0 = 1.92596299112661746887e-08;
extern const f64 D_089554D8;
const f64 D_089554E0 = 0.25;
const f64 D_089554E8 = 1.0 / 3.0;
const f64 D_089554F0 = 0.5;
const f64 D_089554F8 = 3.0;
const f64 D_08955500 = -1.0;

#define zero  D_08955400
#define one   D_08955408
#define two   D_08955410
#define two53 D_08955418
#define huge  D_08955420
#define tiny  D_08955428
#define L1    D_08955430
#define L2    D_08955438
#define L3    D_08955440
#define L4    D_08955448
#define L5    D_08955450
#define L6    D_08955458
#define P1    D_08955460
#define P2    D_08955468
#define P3    D_08955470
#define P4    D_08955478
#define P5    D_08955480
#define lg2   D_08955488
#define lg2_h D_08955490
#define lg2_l D_08955498
#define ovt   D_089554A0
#define cp    D_089554A8
#define cp_h  D_089554B0
#define cp_l  D_089554B8
#define ivln2   D_089554C0
#define ivln2_h D_089554C8
#define ivln2_l D_089554D0

#define EXTRACT_WORDS(hi_, lo_, d_) do { DB _u; _u.d = (d_); (hi_) = _u.w.hi; (lo_) = _u.w.lo; } while (0)
#define GET_HIGH_WORD(hi_, d_)      do { DB _u; _u.d = (d_); (hi_) = _u.w.hi; } while (0)
#define SET_HIGH_WORD(d_, v_)       do { DB _u; _u.d = (d_); _u.w.hi = (v_); (d_) = _u.d; } while (0)
#define SET_LOW_WORD(d_, v_)        do { DB _u; _u.d = (d_); _u.w.lo = (v_); (d_) = _u.d; } while (0)

f64 soft_double_pow(f64 x, f64 y) {
    f64 z, ax, z_h, z_l, p_h, p_l;
    f64 y1, t1, t2, r, s, t, u, v, w, sn;
    s32 i, j, k, yisint, n, sign;
    s32 hx, hy, ix, iy;
    u32 lx, ly;

    EXTRACT_WORDS(hx, lx, x);
    EXTRACT_WORDS(hy, ly, y);
    ix = hx & 0x7fffffff;
    iy = hy & 0x7fffffff;

    if ((iy | ly) == 0) return one;

    if (ix > 0x7ff00000 || ((ix == 0x7ff00000) && (lx != 0)) ||
        iy > 0x7ff00000 || ((iy == 0x7ff00000) && (ly != 0)))
        return x + y;

    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) yisint = 2;
        else if (iy >= 0x3ff00000) {
            k = (iy >> 20) - 0x3ff;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((j << (52 - k)) == ly) yisint = 2 - (j & 1);
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) yisint = 2 - (j & 1);
            }
        }
    }

    if (ly == 0) {
        if (iy == 0x7ff00000) {
            if (((ix - 0x3ff00000) | lx) == 0)
                return zero;
            else if (ix >= 0x3ff00000)
                return (hy >= 0) ? y : zero;
            else
                return (hy < 0) ? -y : zero;
        }
        if (iy == 0x3ff00000) {
            if (hy < 0) return one / x;
            else return x;
        }
        if (hy == 0x40000000) return x * x;
        if (hy == 0x3fe00000) {
            if (hx >= 0) return math_sqrt_core_f64(x);
        }
    }

    ax = math_abs_f64(x);

    if (lx == 0) {
        if (ix == 0x7ff00000 || ix == 0 || ix == 0x3ff00000) {
            z = ax;
            if (hy < 0) z = one / z;
            if (hx < 0) {
                if (((ix - 0x3ff00000) | yisint) == 0) {
                    z = zero / zero;
                } else if (yisint == 1)
                    z = -z;
            }
            return z;
        }
    }

    sign = ((u32)hx >> 31) - 1;
    if ((sign | yisint) == 0) return zero / zero;

    if (iy > 0x41e00000) {
        if (iy > 0x43f00000) {
            if (ix <= 0x3fefffff) return (hy < 0) ? D_089554D8 : zero;
            if (ix >= 0x3ff00000) return (hy > 0) ? D_089554D8 : zero;
        }
        if (ix < 0x3fefffff) return (hy < 0) ? D_089554D8 : zero;
        if (ix > 0x3ff00000) return (hy > 0) ? D_089554D8 : zero;
        t = x - one;
        w = (t * t) * (D_089554F0 - t * (D_089554E8 - t * D_089554E0));
        u = ivln2_h * t;
        v = t * ivln2_l - w * ivln2;
        t1 = u + v;
        SET_LOW_WORD(t1, 0);
        t2 = v - (t1 - u);
    } else {
        f64 s2, s_h, s_l, t_h, t_l;
        n = 0;
        if (ix < 0x00100000) {
            ax *= two53; n -= 53; GET_HIGH_WORD(ix, ax);
        }
        n += ((ix) >> 20) - 0x3ff;
        j = ix & 0x000fffff;
        ix = j | 0x3ff00000;
        if (j <= 0x3988E) k = 0;
        else if (j < 0xBB67A) k = 1;
        else { k = 0; n += 1; ix -= 0x00100000; }
        SET_HIGH_WORD(ax, ix);

        u = ax - D_089553D0[k];
        v = one / (ax + D_089553D0[k]);
        s = u * v;
        s_h = s;
        SET_LOW_WORD(s_h, 0);
        t_h = zero;
        SET_HIGH_WORD(t_h, ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18));
        t_l = ax - (t_h - D_089553D0[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = s * s;
        r = s2 * s2 * (L1 + s2 * (L2 + s2 * (L3 + s2 * (L4 + s2 * (L5 + s2 * L6)))));
        r += s_l * (s + s_h);
        s2 = s_h * s_h;
        t_h = D_089554F8 + s2 + r;
        SET_LOW_WORD(t_h, 0);
        t_l = r - ((t_h - D_089554F8) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * s;
        p_h = u + v;
        SET_LOW_WORD(p_h, 0);
        p_l = v - (p_h - u);
        z_h = cp_h * p_h;
        z_l = cp_l * p_h + p_l * cp + D_089553F0[k];
        t = (f64)n;
        t1 = (((z_h + z_l) + D_089553E0[k]) + t);
        SET_LOW_WORD(t1, 0);
        t2 = z_l - (((t1 - t) - D_089553E0[k]) - z_h);
    }

    sn = one;
    if ((sign | (yisint - 1)) == 0) sn = D_08955500;

    y1 = y;
    SET_LOW_WORD(y1, 0);
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_h + p_l;
    EXTRACT_WORDS(j, i, z);
    if (j >= 0x40900000) {
        if (((j - 0x40900000) | i) != 0)
            return sn * huge * huge;
        else {
            if (p_l + ovt > z - p_h) return sn * huge * huge;
        }
    } else if ((j & 0x7fffffff) >= 0x4090cc00) {
        if (((j - 0xc090cc00) | i) != 0)
            return sn * tiny * tiny;
        else {
            if (p_l <= z - p_h) return sn * tiny * tiny;
        }
    }
    i = j & 0x7fffffff;
    k = (i >> 20) - 0x3ff;
    n = 0;
    if (i > 0x3fe00000) {
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7fffffff) >> 20) - 0x3ff;
        t = zero;
        SET_HIGH_WORD(t, n & ~(0x000fffff >> k));
        n = ((n & 0x000fffff) | 0x00100000) >> (20 - k);
        if (j < 0) n = -n;
        p_h -= t;
    }
    t = p_h + p_l;
    SET_LOW_WORD(t, 0);
    u = t * lg2_h;
    v = (p_l - (t - p_h)) * lg2 + t * lg2_l;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (P1 + t * (P2 + t * (P3 + t * (P4 + t * P5))));
    r = (z * t1) / (t1 - two) - (w + z * w);
    z = one - (r - z);
    GET_HIGH_WORD(j, z);
    j += (n << 20);
    if ((j >> 20) <= 0) r = sn * math_scalbn_f64(z, n);
    else { SET_HIGH_WORD(z, j); r = sn * z; }
    return r;
}
