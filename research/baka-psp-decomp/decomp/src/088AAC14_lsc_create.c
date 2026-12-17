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

s32 LSC_Create(s32);                             /* extern */
M2C_UNK lsc_entry_hook_noop();                            /* extern */
M2C_UNK lsc_exit_hook_noop();                            /* extern */

s32 lsc_create(s32 arg0) {
    s32 temp_16;

    lsc_entry_hook_noop();
    temp_16 = LSC_Create(arg0);
    lsc_exit_hook_noop();
    return temp_16;
}
