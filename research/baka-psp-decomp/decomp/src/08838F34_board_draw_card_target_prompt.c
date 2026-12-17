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

M2C_UNK sprite_set_active_resource(M2C_UNK, s32, M2C_UNK *);     /* extern */
M2C_UNK sprite_draw_id_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK sprite_draw_x_advance_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK sprite_draw_horizontal_strip_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK text_block_draw_all(s32, M2C_UNK, M2C_UNK, s32);  /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK board_card_target_state;
extern M2C_UNK board_scene_state;
extern M2C_UNK D_FFFFFF;

void board_draw_card_target_prompt(void) {
    s32 temp_16;
    s32 temp_5;

    if (M2C_FIELD(&board_card_target_state, u8 *, 1) != 0) {
        temp_5 = M2C_FIELD(&board_card_target_state, s16 *, 2) << 0x18;
        temp_16 = temp_5 | (s32) &D_FFFFFF;
        sprite_set_active_resource(0x37, temp_5, &D_FFFFFF);
        texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x370) + 0xC, 0, 0);
        sprite_draw_x_advance_at(0xB0, 0x1E0, 0, 0, 0xFFFF, temp_16);
        sprite_draw_x_advance_at(0xB1, 0x1E0, 0, 0xCE, 0xFFFF, temp_16);
        sprite_draw_horizontal_strip_at(3, 0x64, 0xA, 0x108, 0xFFFF, temp_16);
        sprite_draw_horizontal_strip_at(0x73, 0x10E, 0xD8, 0x5C, 0xFFFF, temp_16);
        sprite_draw_id_at(0x1E, 0x120, 0xD8, 0xFFFF, temp_16);
        sprite_draw_id_at(0x53, 0x148, 0xDC, 0xFFFF, temp_16);
        sprite_draw_horizontal_strip_at(0x73, 0xFC, 0xEA, 0x6E, 0xFFFF, temp_16);
        sprite_draw_id_at(0x1F, 0x10B, 0xEA, 0xFFFF, temp_16);
        sprite_draw_id_at(0x18, 0x140, 0xEE, 0xFFFF, temp_16);
        sprite_draw_horizontal_strip_at(0x73, 0xEA, 0xFD, 0x80, 0xFFFF, temp_16);
        sprite_draw_id_at(0x20, 0xFC, 0xFC, 0xFFFF, temp_16);
        sprite_draw_id_at(0x52, 0x11E, 0x100, 0xFFFF, temp_16);
        text_block_draw_all(M2C_FIELD(&board_scene_state, s32 *, 0x134), 0, 0, temp_16);
    }
}
