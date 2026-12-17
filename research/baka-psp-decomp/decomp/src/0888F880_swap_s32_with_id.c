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

void swap_s32_with_id(s32 *arg0, u8 *arg1, s32 *arg2, u8 *arg3) {
    s32 temp_8;
    u8 temp_10;

    temp_8 = *arg0;
    temp_10 = *arg1;
    *arg0 = *arg2;
    *arg1 = *arg3;
    *arg2 = temp_8;
    *arg3 = temp_10;
}
