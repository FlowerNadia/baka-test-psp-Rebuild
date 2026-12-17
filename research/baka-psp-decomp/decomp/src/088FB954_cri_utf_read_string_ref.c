/* m2c draft; psp-gcc-1.7.1 -O2 -G0. */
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

s32 cri_utf_read_string_ref(void *arg0, void *arg1) {
    s32 temp_3;
    s32 var_2;

    temp_3 = (M2C_FIELD(arg1, u8 *, 0) << 0x18) | (M2C_FIELD(arg1, u8 *, 1) << 0x10) | (M2C_FIELD(arg1, u8 *, 2) << 8) | M2C_FIELD(arg1, u8 *, 3);
    var_2 = 0;
    if (temp_3 != 0) {
        var_2 = M2C_FIELD(arg0, s32 *, 0x1C) + temp_3;
    }
    return var_2;
}
