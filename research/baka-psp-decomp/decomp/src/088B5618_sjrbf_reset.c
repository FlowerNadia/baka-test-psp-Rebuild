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

M2C_UNK sjrbf_reset_unlocked(s32);                         /* extern */
M2C_UNK sj_lock();                            /* extern */
M2C_UNK sj_unlock();                            /* extern */

void sjrbf_reset(s32 arg0) {
    sj_lock();
    sjrbf_reset_unlocked(arg0);
    sj_unlock();
}
