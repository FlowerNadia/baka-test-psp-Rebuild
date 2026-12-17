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

M2C_UNK dialogue_step_draw_color_pulse(s16, s16, M2C_UNK);           /* extern */
M2C_UNK dialogue_draw_stack_shading();                            /* extern */
M2C_UNK screen_effect_draw();                            /* extern */
M2C_UNK scenario_draw_noise_overlay();                            /* extern */
extern M2C_UNK dialogue_script_state;

void scenario_draw_screen_overlays(void) {
    dialogue_step_draw_color_pulse(M2C_FIELD(&dialogue_script_state, s16 *, 0x19C), M2C_FIELD(&dialogue_script_state, s16 *, 0x19E), 5);
    screen_effect_draw();
    scenario_draw_noise_overlay();
    dialogue_draw_stack_shading();
}
