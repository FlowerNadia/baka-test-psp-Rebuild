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

M2C_UNK sprite_draw_id_at(M2C_UNK, s16, s16, M2C_UNK, s32); /* extern */
M2C_UNK sprite_draw_x_advance_at(M2C_UNK, M2C_UNK, s16, s16, M2C_UNK, s32); /* extern */
M2C_UNK sprite_draw_horizontal_strip_at(M2C_UNK, s32, s32, M2C_UNK, M2C_UNK, s32); /* extern */

void board_draw_comparison_row_frame(s16 arg0, s16 arg1, s32 arg2) {
    s16 temp_4;

    sprite_draw_horizontal_strip_at(0xBA, arg0 & 0xFFFF, arg1 & 0xFFFF, 0x30, 0xFFFF, arg2);
    temp_4 = arg0 + 0x44;
    sprite_draw_x_advance_at(0xBD, 0x74, temp_4, arg1, 0xFFFF, arg2);
    sprite_draw_id_at(0xBE, (s16) (temp_4 + 0x74), arg1, 0xFFFF, arg2);
}
