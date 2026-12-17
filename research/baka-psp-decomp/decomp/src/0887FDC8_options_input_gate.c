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

s32 options_install_toggle();                                /* extern */
s32 options_open_sublist();                                /* extern */
s32 input_map_poll(M2C_UNK *, M2C_UNK);              /* extern */
extern M2C_UNK options_scene_state;

void options_input_gate(void) {
    s32 temp_2;

    M2C_FIELD(&options_scene_state, s16 *, 0xB6) = 0;
    if ((options_install_toggle() != 0) && (options_open_sublist() != 0) && ((temp_2 = input_map_poll(&options_scene_state, 0), (temp_2 == -1)) || (temp_2 == -2))) {
        M2C_FIELD(&options_scene_state, s8 *, 0xB0) = 3;
    }
}
