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

s32 battle_step_portrait_shake(s32);                             /* extern */
s32 battle_step_displayed_points();                                /* extern */

s32 battle_step_shake_and_points(s32 arg0) {
    s32 temp_16;

    temp_16 = battle_step_portrait_shake(arg0 & 0xFF) & 0xFF;
    return ((temp_16 + battle_step_displayed_points()) & 0xFF) == 2;
}
