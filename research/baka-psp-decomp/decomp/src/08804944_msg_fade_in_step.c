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

s32 msg_step_alpha(s32, M2C_UNK);                    /* extern */
s32 msg_scaled_step(s32);                             /* extern */
extern M2C_UNK fade_api;
extern M2C_UNK dialogue_script_state;

s32 msg_fade_in_step(s32 arg0) {
    s32 var_18;

    var_18 = 0xFF;
    if (M2C_FIELD(&fade_api, s32 (**)(M2C_UNK), 0xC)(M2C_FIELD(&fade_api, s32 (**)(M2C_UNK), 0xC)) == 0) {
        var_18 = msg_scaled_step(arg0);
    }
    if (msg_step_alpha(var_18, 1) != 0) {
        M2C_FIELD(&dialogue_script_state, s8 *, 0xC7A) = 0;
        return 1;
    }
    return 0;
}
