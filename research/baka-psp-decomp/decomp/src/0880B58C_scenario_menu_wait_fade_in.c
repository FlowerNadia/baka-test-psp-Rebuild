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

s32 scenario_menu_wait_fade_in(void) {
    if (M2C_FIELD(&fade_api, s32 (**)(M2C_UNK, M2C_UNK), 0x20)(8, M2C_FIELD(&fade_api, s32 (**)(M2C_UNK, M2C_UNK), 0x20)) != 0) {
        M2C_FIELD(&dialogue_script_state, s8 *, 0x954) = 5;
    }
    return 0;
}
