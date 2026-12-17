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

void angle_add_wrap_pi(f32 *arg0, f32 fparg0) {
    f32 temp_f12;

    temp_f12 = *arg0 + fparg0;
    *arg0 = temp_f12;
    if (!(fparg0 <= 0.0f)) {
        if (!(temp_f12 <= 3.1415927f)) {
            *arg0 = temp_f12 - 6.2831855f;
        }
    } else if (temp_f12 < -3.1415927f) {
        *arg0 = temp_f12 + 6.2831855f;
    }
}
