/* identical to svm_set_lock_callback (matched), with its names changed by decompdecomp */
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

extern M2C_UNK D_08AE5A6C;

void svm_set_aux_callback_b(s32 arg0, s32 arg1) {
    M2C_FIELD(&D_08AE5A6C, s32 *, 0) = arg0;
    M2C_FIELD(&D_08AE5A6C, s32 *, 4) = arg1;
}
