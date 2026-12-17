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

M2C_UNK voice_stop_dialogue();                            /* extern */
M2C_UNK voice_stop_channel3_cue(M2C_UNK);                     /* extern */
s32 board_dialogue_poll_advance();                                /* extern */
extern M2C_UNK board_reaction_state;

void scene_op_fffb_wait_advance(void) {
    if (board_dialogue_poll_advance() != 0) {
        voice_stop_channel3_cue(0xFFFF);
        voice_stop_dialogue();
        M2C_FIELD(&board_reaction_state, s8 *, 0xF) = 0;
        M2C_FIELD(&board_reaction_state, s32 *, 0x44) = (s32) (M2C_FIELD(&board_reaction_state, s32 *, 0x44) + 2);
    }
}
