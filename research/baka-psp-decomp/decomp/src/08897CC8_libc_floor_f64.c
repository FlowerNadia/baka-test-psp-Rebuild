/* identical to math_floor_f64 (matched), with its names changed by decompdecomp */
typedef union {
    f64 value;
    struct {
        u32 lsw;
        s32 msw;
    } parts;
} ieee_double_shape_type;

extern f64 __adddf3(f64, f64);
extern const f64 D_08949A58;
extern const f64 D_08949AC8;

f64 libc_floor_f64(f64 x) {
    s32 i0, j0;
    u32 i1, i, j;
    {
        ieee_double_shape_type ew_u;
        ew_u.value = x;
        i0 = ew_u.parts.msw;
        i1 = ew_u.parts.lsw;
    }
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (__adddf3(x, D_08949A58) > D_08949AC8) {
                if (i0 >= 0) {
                    i0 = i1 = 0;
                } else if (((i0 & 0x7fffffff) | i1) != 0) {
                    i0 = 0xbff00000;
                    i1 = 0;
                }
            }
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0) {
                return x;
            }
            if (__adddf3(x, D_08949A58) > D_08949AC8) {
                if (i0 < 0) {
                    i0 += (0x00100000) >> j0;
                }
                i0 &= (~i);
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) {
            return x + x;
        } else {
            return x;
        }
    } else {
        i = ((u32)0xffffffff) >> (j0 - 20);
        if ((i1 & i) == 0) {
            return x;
        }
        if (__adddf3(x, D_08949A58) > D_08949AC8) {
            if (i0 < 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = i1 + (1 << (52 - j0));
                    if (j < i1) {
                        i0 += 1;
                    }
                    i1 = j;
                }
            }
            i1 &= (~i);
        }
    }
    {
        ieee_double_shape_type iw_u;
        iw_u.parts.msw = i0;
        iw_u.parts.lsw = i1;
        x = iw_u.value;
    }
    return x;
}
