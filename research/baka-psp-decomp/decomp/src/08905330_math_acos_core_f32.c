/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 math_sqrt_core_f32(f32); /* extern */
extern M2C_UNK D_7FFFFFFF;

f32 math_acos_core_f32(f32 fparg0) {
    union {f32 f;s32 i;} sp0;
    union {f32 f;s32 i;} sp4;
    union {f32 f;s32 i;} sp8;
    f32 spC; f32 df;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f17;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f22;
    f32 var_f0;
    s32 hx; s32 temp_5;
    s32 temp_6;

    sp0.f = fparg0;
    hx=sp0.i;
    temp_5 = hx & (s32) &D_7FFFFFFF;
    if (temp_5 == 0x3F800000) {
        if (hx > 0) {
            var_f0 = 0.0f;
        } else {
            var_f0 = 3.1415927f;
        }
        return var_f0;
    }
    if (temp_5 > 0x3F800000) return 0.0f/0.0f;
    {
        temp_6 = temp_5 < 0x3F000000;
        if (temp_6 != 0) {
            if (temp_5 <= 0x23000000) {
                return 1.5707964f;
            }
            temp_f13_2 = fparg0 * fparg0;
            return 1.5707963f - (fparg0 - (7.5497894e-8f - (((temp_f13_2 * ((temp_f13_2 * ((temp_f13_2 * ((temp_f13_2 * ((temp_f13_2 * ((temp_f13_2 * 0.00003479331f) + 0.000791535f)) + -0.040055536f)) + 0.20121253f)) + -0.32556581f)) + 0.16666667f)) / ((temp_f13_2 * ((temp_f13_2 * ((temp_f13_2 * ((temp_f13_2 * 0.077038154f) + -0.688284f)) + 2.0209458f)) + -2.403395f)) + 1.0f)) * fparg0)));
        }
        if (hx < 0) {
            temp_f12 = (fparg0 + 1.0f) * 0.5f;
            temp_f18 = temp_f12 * ((temp_f12 * 0.00003479331f) + 0.000791535f);
            temp_f19 = (temp_f12 * ((temp_f12 * ((temp_f12 * 0.077038154f) + -0.688284f)) + 2.0209458f)) + -2.403395f;
            temp_f17 = temp_f12 * temp_f19;
            temp_f13 = (temp_f12 * ((temp_f12 * ((temp_f12 * (temp_f18 + -0.040055536f)) + 0.20121253f)) + -0.32556581f)) + 0.16666667f;
            temp_f13=temp_f12*temp_f13;temp_f17=temp_f17+1.0f;
            temp_f0_2 = math_sqrt_core_f32(temp_f12);
            return 3.1415925f - ((temp_f0_2 + (((temp_f13/temp_f17) * temp_f0_2) - 7.5497894e-8f)) * 2.0f);
        }
        spC = 2.0f;
        temp_f22 = (1.0f - fparg0) * 0.5f;
        temp_f0 = math_sqrt_core_f32(temp_f22);
        sp4.f = temp_f0;
        sp8.i = sp4.i & ~0xFFF;
        df=sp8.f;
        {f32 c=(temp_f22-df*df)/(temp_f0+df); f32 p=temp_f22 * ((temp_f22 * ((temp_f22 * ((temp_f22 * ((temp_f22 * ((temp_f22 * 0.00003479331f) + 0.000791535f)) + -0.040055536f)) + 0.20121253f)) + -0.32556581f)) + 0.16666667f); f32 q=(temp_f22 * ((temp_f22 * ((temp_f22 * ((temp_f22 * 0.077038154f) + -0.688284f)) + 2.0209458f)) + -2.403395f)) + 1.0f;f32 r=p/q; f32 w=r*temp_f0+c;return (df+w)*spC;}
    }
    return 0.0f / 0.0f;
}
