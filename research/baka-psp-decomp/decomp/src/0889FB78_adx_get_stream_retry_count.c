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

void adx_enter_noop(void);                            /* extern */
void adx_leave_noop(void);                            /* extern */

s32 adx_get_stream_retry_count(void *arg0) {
    s32 temp_16;

    adx_enter_noop();
    temp_16 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x50);
    adx_leave_noop();
    return temp_16;
}
