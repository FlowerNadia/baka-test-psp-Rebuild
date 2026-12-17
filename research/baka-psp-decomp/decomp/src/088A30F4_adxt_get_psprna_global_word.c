/* m2c draft; psp-gcc-1.3.1 -O2 -G0. */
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

s32 adx_output_get_global_word();                                /* extern */
M2C_UNK adx_enter_noop();                            /* extern */
M2C_UNK adx_leave_noop();                            /* extern */

s32 adxt_get_psprna_global_word(void) {
    s32 temp_16;

    adx_enter_noop();
    temp_16 = adx_output_get_global_word();
    adx_leave_noop();
    return temp_16;
}
