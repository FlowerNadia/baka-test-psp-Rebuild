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

M2C_UNK dialogue_reset_after_scenario(M2C_UNK *);                   /* extern */
M2C_UNK scenario_init_saved_substructures();                            /* extern */
M2C_UNK scenario_reset_saved_record_list();                            /* extern */
M2C_UNK event_hook_dispatch(M2C_UNK, u16);                /* extern */
M2C_UNK script_clear_label_stack();                            /* extern */
extern M2C_UNK scenario_session;
extern M2C_UNK scenario_modes;
extern M2C_UNK game_runtime_flags;

void script_finish_scenario(void) {
    event_hook_dispatch(0, M2C_FIELD(&scenario_session, u16 *, 0xB2));
    event_hook_dispatch(3, M2C_FIELD(&scenario_session, s32 *, 0) & 0xFFFF);
    M2C_FIELD(&scenario_modes, s8 *, 2) = 3;
    dialogue_reset_after_scenario(&scenario_modes);
    M2C_FIELD(&scenario_session, s8 *, 0xC2) = 0;
    scenario_init_saved_substructures();
    scenario_reset_saved_record_list();
    script_clear_label_stack();
    M2C_FIELD(&game_runtime_flags, s16 *, 0xC) = 0;
}
