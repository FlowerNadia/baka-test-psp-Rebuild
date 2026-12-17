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

s32 screen_effect_start(M2C_UNK, u8, u16);                /* extern */
M2C_UNK screen_effect_set_tile_alpha_byte(u8);                          /* extern */
s32 script_image_is_valid(u8);                              /* extern */
M2C_UNK texture_set_group4_descriptor_index(M2C_UNK);                     /* extern */
M2C_UNK texture_set_selected_group4_offsets(M2C_UNK, M2C_UNK);            /* extern */
extern M2C_UNK scenario_session;
extern M2C_UNK dialogue_script_state;

s32 scenario_menu_restore_effect_step(void) {
    if (M2C_FIELD(&dialogue_script_state, u8 *, 0x958) == 0) {
        if (M2C_FIELD(&dialogue_script_state, u8 *, 0x1BC) == 0) {
            if (screen_effect_start(0, M2C_FIELD(&scenario_session, u8 *, 0x1F1), M2C_FIELD(&scenario_session, u16 *, 0x1F2)) != 0) {
                screen_effect_set_tile_alpha_byte(M2C_FIELD(&dialogue_script_state, u8 *, 0x956));
                goto block_7;
            }
        } else if ((M2C_FIELD(&dialogue_script_state, u8 *, 0x1BC) != 2) || (screen_effect_start(2, 0U, 0U) != 0)) {
block_7:
            M2C_FIELD(&dialogue_script_state, u8 *, 0x958) = (u8) (M2C_FIELD(&dialogue_script_state, u8 *, 0x958) + 1);
        }
    } else {
        if (script_image_is_valid(M2C_FIELD(&dialogue_script_state, u8 *, 0x958)) != 0) {
            texture_set_group4_descriptor_index(1);
            texture_set_selected_group4_offsets(0x50000, 0x7C00);
        }
        M2C_FIELD(&dialogue_script_state, s8 *, 0x954) = 2;
        M2C_FIELD(&dialogue_script_state, u8 *, 0x958) = 0U;
    }
    return 0;
}
