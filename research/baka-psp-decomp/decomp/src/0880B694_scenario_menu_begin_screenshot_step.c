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

s32 msg_fade_out_step(M2C_UNK);                         /* extern */
M2C_UNK screenshot_clear_state();                            /* extern */
M2C_UNK system_menu_set_alpha(M2C_UNK);                     /* extern */
s32 audio_transition_both_to_sentinel(M2C_UNK);                         /* extern */
extern M2C_UNK dialogue_script_state;

s32 scenario_menu_begin_screenshot_step(void) {
    if ((audio_transition_both_to_sentinel(0) != 0) && (msg_fade_out_step(0xFF) != 0)) {
        system_menu_set_alpha(0);
        screenshot_clear_state();
        M2C_FIELD(&dialogue_script_state, s8 *, 0x954) = 7;
        M2C_FIELD(&dialogue_script_state, s16 *, 0x95A) = 0;
        M2C_FIELD(&dialogue_script_state, s8 *, 0x957) = 1;
    }
    return 0;
}
