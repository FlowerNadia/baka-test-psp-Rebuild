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

M2C_UNK backlog_build_index();                            /* extern */
extern M2C_UNK dialogue_script_state;

s32 backlog_open(void) {
    backlog_build_index();
    M2C_FIELD(&dialogue_script_state, s16 *, 0x2B0) = 0xFF;
    M2C_FIELD(&dialogue_script_state, s16 *, 0x2B2) = 0;
    if (M2C_FIELD(&dialogue_script_state, u8 *, 0x904) != 0xFF) {
        M2C_FIELD(&dialogue_script_state, s8 *, 0x909) = 1;
        M2C_FIELD(&dialogue_script_state, s8 *, 0x906) = 1;
        M2C_FIELD(&dialogue_script_state, s8 *, 0x933) = 0;
        M2C_FIELD(&dialogue_script_state, s8 *, 0x90C) = -1;
        M2C_FIELD(&dialogue_script_state, s8 *, 0x90D) = -1;
        M2C_FIELD(&dialogue_script_state, s8 *, 0x21C) = 0;
        return 1;
    }
    return 0;
}
