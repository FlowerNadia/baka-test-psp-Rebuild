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

s32 screen_effect_start(M2C_UNK, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK scene_api;
extern M2C_UNK scenario_session;
extern M2C_UNK dialogue_script_state;

void script_op_start_wave_texture(void) {
    M2C_FIELD(&dialogue_script_state, s8 *, 0xC) = 0;
    M2C_FIELD(&dialogue_script_state, s8 *, 0xE) = 0;
    M2C_FIELD(&scenario_session, s16 *, 0x140) = 0;
    if (screen_effect_start(2, 0, 0) != 0) {
        M2C_FIELD(&scenario_session, s16 *, 0x142) = M2C_FIELD(&scene_api, s16 (**)(M2C_UNK), 0x30)(M2C_FIELD(&scene_api, s16 (**)(M2C_UNK), 0x30));
        M2C_FIELD(&dialogue_script_state, s32 *, 4) = (s32) (M2C_FIELD(&dialogue_script_state, s32 *, 4) + 2);
    }
}
