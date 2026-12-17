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

u32 cri_heap_pointer_if_in_bounds(void *arg0, u32 arg1) {
    u32 var_3;

    var_3 = 0;
    if ((((arg0 == NULL) | (arg1 == 0)) == 0) && ((var_3 = arg1, ((arg1 < (u32) M2C_FIELD(arg0, u32 *, 0xC)) != 0)) || ((u32) M2C_FIELD(arg0, u32 *, 0x10) < arg1))) {
        var_3 = 0;
    }
    return var_3;
}
