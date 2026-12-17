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

M2C_UNK msg_step_alpha(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK sound_play_rotating_effect(M2C_UNK);                     /* extern */
extern M2C_UNK scene_api;
extern M2C_UNK dialogue_script_state;

void msg_toggle_hidden_in_scene3(void) {
    if (M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x48)(M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x48)) == 3) {
        if (M2C_FIELD(&dialogue_script_state, u8 *, 0xC7A) == 0) {
            msg_step_alpha(0xFF, 0);
            M2C_FIELD(&dialogue_script_state, u8 *, 0xC7A) = 1U;
        } else {
            msg_step_alpha(0xFF, 1);
            M2C_FIELD(&dialogue_script_state, u8 *, 0xC7A) = 0U;
        }
        sound_play_rotating_effect(0);
    }
}
