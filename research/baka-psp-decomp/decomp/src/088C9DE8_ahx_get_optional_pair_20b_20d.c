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

void ahx_get_optional_pair_20b_20d(void *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = 0;
    *arg2 = -0x2D;
    if (M2C_FIELD(arg0, s8 *, 0x1A9) != 0) {
        if (M2C_FIELD(arg0, s8 *, 0x20A) > 0) {
            *arg1 = (s32) M2C_FIELD(arg0, s8 *, 0x20B);
        }
        if (M2C_FIELD(arg0, s8 *, 0x20C) > 0) {
            *arg2 = (s32) M2C_FIELD(arg0, s8 *, 0x20D);
        }
    }
}
