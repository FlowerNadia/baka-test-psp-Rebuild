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

extern M2C_UNK dialogue_script_state;

s32 script_lower_level_to_negative_limit(s32 arg0) {
    s32 temp_5;

    temp_5 = M2C_FIELD(&dialogue_script_state, s32 *, 0xC6C) - arg0;
    M2C_FIELD(&dialogue_script_state, s32 *, 0xC6C) = temp_5;
    if (temp_5 < -0xFE) {
        M2C_FIELD(&dialogue_script_state, s32 *, 0xC6C) = -0xFF;
        M2C_FIELD(&dialogue_script_state, s8 *, 0xC74) = 0;
        return 1;
    }
    return 0;
}
