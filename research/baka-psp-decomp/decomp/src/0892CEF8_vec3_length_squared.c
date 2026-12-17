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

f32 vec3_length_squared(void *arg0) {
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f14;

    temp_f12 = M2C_FIELD(arg0, f32 *, 0);
    temp_f13 = M2C_FIELD(arg0, f32 *, 4);
    temp_f14 = M2C_FIELD(arg0, f32 *, 8);
    return (temp_f12 * temp_f12) + (temp_f13 * temp_f13) + (temp_f14 * temp_f14);
}
