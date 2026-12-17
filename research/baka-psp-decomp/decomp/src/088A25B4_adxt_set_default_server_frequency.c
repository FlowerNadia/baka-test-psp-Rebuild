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

M2C_UNK adx_enter_noop();                            /* extern */
M2C_UNK adx_leave_noop();                            /* extern */
extern s32 adxt_default_server_frequency;
extern s32 adxt_last_server_frequency;

void adxt_set_default_server_frequency(s32 arg0) {
    adx_enter_noop();
    adxt_last_server_frequency = arg0;
    adxt_default_server_frequency = arg0;
    adx_leave_noop();
}
