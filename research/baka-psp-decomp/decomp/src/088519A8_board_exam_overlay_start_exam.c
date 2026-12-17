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

M2C_UNK exam_begin(s32, u8, u8, M2C_UNK, u8);    /* extern */
extern s8 board_exam_overlay_state;
extern M2C_UNK board_scene_state;

void board_exam_overlay_start_exam(void) {
    M2C_FIELD(&board_scene_state, s8 *, 0x19) = 0;
    M2C_FIELD(&board_scene_state, s8 *, 0x24) = 0;
    M2C_FIELD(&board_scene_state, s8 *, 0x25) = 0;
    board_exam_overlay_state = 1;
    exam_begin(M2C_FIELD(&board_scene_state, s32 *, 0xC4), M2C_FIELD(&board_scene_state, u8 *, 0x46), M2C_FIELD(&board_scene_state, u8 *, 0x4A), 1, M2C_FIELD(&board_scene_state, u8 *, 0x46));
}
