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

s32 screen_effect_start(u8, u8, u16);                     /* extern */
M2C_UNK scenario_start_grid_effect_step(s32, M2C_UNK);                /* extern */
M2C_UNK particles_start_preset(u8, u8, u8, s32);             /* extern */
extern M2C_UNK scenario_session;

s32 scenario_restore_screen_effect(void) {
    if (screen_effect_start(M2C_FIELD(&scenario_session, u8 *, 0x1F0), M2C_FIELD(&scenario_session, u8 *, 0x1F1), M2C_FIELD(&scenario_session, u16 *, 0x1F2)) != 0) {
        if (M2C_FIELD(&scenario_session, u8 *, 0x206) != 0) {
            particles_start_preset(M2C_FIELD(&scenario_session, u8 *, 0x206), M2C_FIELD(&scenario_session, u8 *, 0x207), M2C_FIELD(&scenario_session, u8 *, 0x205), M2C_FIELD(&scenario_session, s32 *, 0x208) & 0xFF);
        }
        if (M2C_FIELD(&scenario_session, s16 *, 0x20C) != 0) {
            scenario_start_grid_effect_step(M2C_FIELD(&scenario_session, s16 *, 0x20C) & 0xFF, 2);
        }
        return 1;
    }
    return 0;
}
