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

s32 cri_utf_get_column_default(void *arg0, s32 arg1, void *arg2) {
    s32 var_5;
    void *temp_4;

    temp_4 = (arg1 * 0x28) + M2C_FIELD(arg0, s32 *, 0x34);
    var_5 = 0;
    if (M2C_FIELD(temp_4, u8 *, 8) != 0) {
        var_5 = 1;
        M2C_FIELD(arg2, s32 *, 0) = (s32) M2C_FIELD(temp_4, s32 *, 0x10);
        M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(temp_4, s32 *, 0x14);
        M2C_FIELD(arg2, s32 *, 8) = (s32) M2C_FIELD(temp_4, s32 *, 0x18);
        M2C_FIELD(arg2, s32 *, 0xC) = (s32) M2C_FIELD(temp_4, s32 *, 0x1C);
        M2C_FIELD(arg2, s32 *, 0x10) = (s32) M2C_FIELD(temp_4, s32 *, 0x20);
        M2C_FIELD(arg2, s32 *, 0x14) = (s32) M2C_FIELD(temp_4, s32 *, 0x24);
    }
    return var_5;
}
