/* m2c draft; psp-gcc-1.7.1 -O3 -G0. */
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

s32 cri_io_call_write_slot_12(void *arg0, s32 arg1) {
    s32 (*temp_3)(s32);
    s32 var_2;

    var_2 = -1;
    temp_3 = M2C_FIELD(arg0, s32 (**)(s32), 0x30);
    if (temp_3 != NULL) {
        var_2 = temp_3(arg1);
    }
    return var_2;
}
