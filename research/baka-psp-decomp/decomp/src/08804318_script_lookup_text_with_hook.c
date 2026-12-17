/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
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

M2C_UNK script_get_text_ptr(s32);                         /* extern */
M2C_UNK event_hook_dispatch(M2C_UNK, s32);                /* extern */

void script_lookup_text_with_hook(s32 arg0) {
    s32 temp_16;

    temp_16 = arg0 & 0xFFFF;
    event_hook_dispatch(3, temp_16);
    script_get_text_ptr(temp_16);
}
