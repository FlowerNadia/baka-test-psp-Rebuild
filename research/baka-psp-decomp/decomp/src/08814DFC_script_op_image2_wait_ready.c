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

M2C_UNK script_image2_reset(u16, u8);                     /* extern */
extern M2C_UNK dialogue_script_state;

void script_op_image2_wait_ready(void) {
    M2C_FIELD(&dialogue_script_state, s8 *, 0xC) = 0;
    M2C_FIELD(&dialogue_script_state, s8 *, 0xE) = 0;
    M2C_FIELD(&dialogue_script_state, s8 *, 0x1F3) = 1;
    if ((M2C_FIELD(&dialogue_script_state, u8 *, 0x1F2) == 0) && (M2C_FIELD(&dialogue_script_state, u16 *, 0x1F4) == 0)) {
        script_image2_reset(M2C_FIELD(&dialogue_script_state, u16 *, 0x1F4), M2C_FIELD(&dialogue_script_state, u8 *, 0x1F2));
        M2C_FIELD(&dialogue_script_state, s32 *, 4) = (s32) (M2C_FIELD(&dialogue_script_state, s32 *, 4) + 2);
    }
}
