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

void board_build_card_player_prompt(void) {
    text_block_reset(M2C_FIELD(&board_scene_state, s32 *, 0x134));
    text_block_init(M2C_FIELD(&board_scene_state, s32 *, 0x134), 0, 0x12, 0, 0, 0x3D);
    text_block_append_string(M2C_FIELD(&board_scene_state, s32 *, 0x134), 0, 0x3C, 0xB1, 0x10);
    text_block_build_texture(M2C_FIELD(&board_scene_state, s32 *, 0x134));
}
