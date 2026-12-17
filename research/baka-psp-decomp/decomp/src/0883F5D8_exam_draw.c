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

M2C_UNK exam_draw_intro_pieces(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK exam_draw_progress_panel(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK exam_draw_rating_icon(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK exam_draw_score_comparison(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK exam_draw_results_panel(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK text_block_draw_all(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK board_dialogue_draw(M2C_UNK, M2C_UNK);            /* extern */
extern M2C_UNK board_scene_state;

void exam_draw(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x34) != 0) {
        exam_draw_intro_pieces(arg0, 0x92, 0x6E, -1);
    }
    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        exam_draw_progress_panel(arg0, 0xB0, 0xB8, -1);
    }
    if (M2C_FIELD(arg0, u8 *, 0x3C) != 0) {
        exam_draw_results_panel(arg0, 0x8E, 0x74, -1);
    }
    if (M2C_FIELD(arg0, u8 *, 0x3D) != 0) {
        exam_draw_rating_icon(arg0, 0x102, 0x48, -1);
    }
    if (M2C_FIELD(arg0, u8 *, 0x3E) != 0) {
        exam_draw_score_comparison(arg0, 0x84, 0xB8, -1);
    }
    if (M2C_FIELD(arg0, u8 *, 0x3F) != 0) {
        board_dialogue_draw(-1, 0);
    }
    if (M2C_FIELD(arg0, u8 *, 0x40) != 0) {
        text_block_draw_all(M2C_FIELD(&board_scene_state, s32 *, 0x130), 0xF0, 0xB8, -1);
    }
}
