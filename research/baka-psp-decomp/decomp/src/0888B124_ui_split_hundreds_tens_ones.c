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

void ui_split_hundreds_tens_ones(u32 arg0, u16 *arg1, s16 *arg2, s16 *arg3) {
    *arg1 = (u16) (arg0 / 100U);
    *arg2 = (s16) ((u32) (arg0 - (*arg1 * 0x64)) / 10U);
    *arg3 = (s16) (arg0 % 10U);
}
