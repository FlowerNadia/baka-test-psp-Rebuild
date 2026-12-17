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

u8 *libc_strchr(u8 *arg0, s32 arg1) {
    s32 temp_5;
    u8 *var_2;
    u8 temp_4;

    var_2 = arg0;
    temp_5 = arg1 & 0xFF;
loop_1:
    temp_4 = *var_2;
    if ((temp_4 != 0) && (temp_4 != temp_5)) {
        var_2 += 1;
        goto loop_1;
    }
    if (temp_4 != temp_5) {
        var_2 = NULL;
    }
    return var_2;
}
