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

s32 snapshot_menu_tick();                                /* extern */
extern M2C_UNK scenario_modes;

s32 scenario_poll_overlay_three(void) {
    s32 temp_2;
    s8 var_4;

    temp_2 = snapshot_menu_tick();
    if (temp_2 != 0) {
        var_4 = 0;
        if (temp_2 == 2) {
            var_4 = 2;
        }
        M2C_FIELD(&scenario_modes, s8 *, 2) = var_4;
        return 2;
    }
    return 0;
}
