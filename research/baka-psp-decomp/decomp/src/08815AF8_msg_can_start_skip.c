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

extern M2C_UNK fade_api;
extern M2C_UNK dialogue_script_state;
extern M2C_UNK scenario_modes;

s32 msg_can_start_skip(void) {
    if ((M2C_FIELD(&fade_api, s32 (**)(M2C_UNK), 0xC)(M2C_FIELD(&fade_api, s32 (**)(M2C_UNK), 0xC)) == 0) && (M2C_FIELD(&scenario_modes, u8 *, 3) == 0) && (M2C_FIELD(&dialogue_script_state, u8 *, 0x221) == 0)) {
        return 1;
    }
    return 0;
}
