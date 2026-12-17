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

s32 sjmem_check_available_unlocked(s32, s32, s32, s32);              /* extern */
M2C_UNK sj_lock();                            /* extern */
M2C_UNK sj_unlock();                            /* extern */

s32 sjmem_check_available(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_17;

    sj_lock();
    temp_17 = sjmem_check_available_unlocked(arg0, arg1, arg2, arg3);
    sj_unlock();
    return temp_17;
}
