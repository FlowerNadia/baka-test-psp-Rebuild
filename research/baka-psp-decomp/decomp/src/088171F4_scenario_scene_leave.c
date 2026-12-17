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

M2C_UNK voice_set_stop_wait_bypass(M2C_UNK);                     /* extern */
extern M2C_UNK dialogue_script_state;
extern M2C_UNK game_runtime_flags;

void scenario_scene_leave(void) {
    M2C_FIELD(&dialogue_script_state, s16 *, 0xC5E) = 0;
    voice_set_stop_wait_bypass(0);
    M2C_FIELD(&game_runtime_flags, s8 *, 0x47) = 0;
}
