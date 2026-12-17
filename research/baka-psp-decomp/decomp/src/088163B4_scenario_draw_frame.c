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

M2C_UNK scenario_draw_play_overlay();                            /* extern */
M2C_UNK scenario_draw_slots_2_to_6();                            /* extern */
M2C_UNK scenario_draw_slot1_and_fade(u8);                          /* extern */
M2C_UNK scenario_draw_mesh_and_particles(M2C_UNK);                     /* extern */
M2C_UNK scenario_draw_screen_overlays();                            /* extern */
M2C_UNK scenario_draw_stagger_overlay();                            /* extern */
M2C_UNK dialogue_draw_window_and_overlays();                            /* extern */
M2C_UNK dialogue_tint_draw_for_mode(M2C_UNK);                     /* extern */
extern M2C_UNK game_runtime_flags;

void scenario_draw_frame(void) {
    if (M2C_FIELD(&game_runtime_flags, u8 *, 0x47) == 0) {
        scenario_draw_slot1_and_fade(M2C_FIELD(&game_runtime_flags, u8 *, 0x47));
    }
    scenario_draw_slots_2_to_6();
    scenario_draw_mesh_and_particles(1);
    scenario_draw_screen_overlays();
    dialogue_tint_draw_for_mode(1);
    dialogue_draw_window_and_overlays();
    scenario_draw_play_overlay();
    scenario_draw_stagger_overlay();
}
