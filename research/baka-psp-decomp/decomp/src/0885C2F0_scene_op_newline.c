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

extern M2C_UNK board_reaction_state;

void scene_op_newline(void) {
    M2C_FIELD(&board_reaction_state, s8 *, 0xD) = 0;
    M2C_FIELD(&board_reaction_state, u8 *, 0xE) = (u8) (M2C_FIELD(&board_reaction_state, u8 *, 0xE) + 1);
    M2C_FIELD(&board_reaction_state, s32 *, 0x44) = (s32) (M2C_FIELD(&board_reaction_state, s32 *, 0x44) + 2);
}
