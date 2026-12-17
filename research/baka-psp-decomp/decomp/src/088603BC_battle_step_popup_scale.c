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

extern M2C_UNK D_08B0FEF8;

s32 battle_step_popup_scale(void) {
    f32 temp_f12;
    f32 var_f13;

    var_f13 = (2.2f - M2C_FIELD(&D_08B0FEF8, f32 *, 0x2B4)) / 12.0f;
    if (var_f13 <= 0.0001f) {
        var_f13 = 0.0001f;
    }
    temp_f12 = M2C_FIELD(&D_08B0FEF8, f32 *, 0x2B4) + var_f13;
    M2C_FIELD(&D_08B0FEF8, f32 *, 0x2B4) = temp_f12;
    if (!(temp_f12 < 2.2f)) {
        M2C_FIELD(&D_08B0FEF8, f32 *, 0x2B4) = 2.2f;
        M2C_FIELD(&D_08B0FEF8, s8 *, 0x2B0) = 0;
    }
    if (!(M2C_FIELD(&D_08B0FEF8, f32 *, 0x2B4) < 1.6f)) {
        return 1;
    }
    return 0;
}
