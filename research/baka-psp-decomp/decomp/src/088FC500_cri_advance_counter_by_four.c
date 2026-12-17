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

extern M2C_UNK D_08954AE0;
extern s32 D_08AE7BB8;
extern M2C_UNK *D_08AE7BBC;

s32 cri_advance_counter_by_four(void) {
    s32 temp_4;

    temp_4 = D_08AE7BB8 + 4;
    D_08AE7BBC = &D_08954AE0;
    D_08AE7BB8 = temp_4;
    return temp_4;
}
