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

s32 save_menu_input_enabled_stub();                                /* extern */
s32 input_map_poll(M2C_UNK *, M2C_UNK);              /* extern */
extern M2C_UNK save_menu_input_bindings;

s32 save_menu_poll_input(void) {
    if (save_menu_input_enabled_stub() != 0) {
        return input_map_poll(&save_menu_input_bindings, 0);
    }
    return 0;
}
