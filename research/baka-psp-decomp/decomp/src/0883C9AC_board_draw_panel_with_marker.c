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
M2C_UNK board_draw_panel(M2C_UNK, s16, s16, s32, s32, s32); /* extern */

void board_draw_panel_with_marker(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    board_draw_panel(0, arg0, arg1, arg2 & 0xFFFF, arg3 & 0xFFFF, arg4);
    sprite_draw_id_at(0xB7, (s16) (arg0 + 0x42), (s16) (arg1 + 0x22), 0xFFFF, arg4);
}
