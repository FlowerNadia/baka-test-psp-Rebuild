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

M2C_UNK text_block_reset(s32);                         /* extern */
M2C_UNK text_block_init(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK text_block_append_string(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK text_block_build_texture(s32);                         /* extern */
extern M2C_UNK board_scene_state;

void board_build_exam_prompt(void) {
    text_block_reset(M2C_FIELD(&board_scene_state, s32 *, 0x134));
    text_block_init(M2C_FIELD(&board_scene_state, s32 *, 0x134), 0, 0xE, 0, 0, 0x3D);
    text_block_append_string(M2C_FIELD(&board_scene_state, s32 *, 0x134), 0, 0x38, 0xB3, 0xC2);
    text_block_append_string(M2C_FIELD(&board_scene_state, s32 *, 0x134), 0, 0x4A, 0x14D, 0xC0);
    text_block_append_string(M2C_FIELD(&board_scene_state, s32 *, 0x134), 0, 0x4B, 0x146, 0xD0);
    text_block_build_texture(M2C_FIELD(&board_scene_state, s32 *, 0x134));
}
