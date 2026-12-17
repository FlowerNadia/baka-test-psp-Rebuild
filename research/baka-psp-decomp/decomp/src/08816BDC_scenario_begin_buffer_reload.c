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

M2C_UNK scenario_reload_noop();                            /* extern */
M2C_UNK scenario_release_buffers();                            /* extern */
extern M2C_UNK scene_api;
extern M2C_UNK dialogue_script_state;

s32 scenario_begin_buffer_reload(void) {
    M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x24)(M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x24));
    scenario_release_buffers();
    scenario_reload_noop();
    M2C_FIELD(&dialogue_script_state, s8 *, 0xC5C) = 9;
    return 0;
}
