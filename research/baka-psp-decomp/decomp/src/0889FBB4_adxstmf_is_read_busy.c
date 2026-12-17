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

M2C_UNK adxstmf_enter_noop();                            /* extern */
M2C_UNK adxstmf_leave_noop();                            /* extern */

s8 adxstmf_is_read_busy(void *arg0) {
    s8 temp_17;

    adxstmf_enter_noop();
    temp_17 = M2C_FIELD(arg0, s8 *, 2);
    adxstmf_leave_noop();
    return temp_17;
}
