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

M2C_UNK scenario_step_wrapped_scroll();                            /* extern */
s32 slot_get_selected_bank(s32);                             /* extern */
M2C_UNK slot_draw_image_layer(s32, s32, M2C_UNK, s16, s16); /* extern */
extern M2C_UNK dialogue_script_state;

void scenario_draw_wrapped_slot(s32 arg0) {
    s32 temp_16;
    s32 temp_17;

    temp_16 = arg0 & 0xFF;
    temp_17 = slot_get_selected_bank(temp_16);
    scenario_step_wrapped_scroll();
    slot_draw_image_layer(temp_16, temp_17, 0xFF, M2C_FIELD(&dialogue_script_state, s16 *, 0x19C), M2C_FIELD(&dialogue_script_state, s16 *, 0x19E));
    slot_draw_image_layer(temp_16, temp_17, 0xFF, (s16) M2C_FIELD(&dialogue_script_state, s32 *, 0x1C8), (s16) M2C_FIELD(&dialogue_script_state, s32 *, 0x1CC));
}
