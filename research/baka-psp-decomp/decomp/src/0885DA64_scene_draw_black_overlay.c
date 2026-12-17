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

M2C_UNK solid_rect_begin(s32, M2C_UNK);                /* extern */
M2C_UNK solid_rect_draw_xywh(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK board_reaction_state;

void scene_draw_black_overlay(s32 arg0) {
    if (M2C_FIELD(&board_reaction_state, s16 *, 0x24) != 0) {
        solid_rect_begin(M2C_FIELD(&board_reaction_state, s16 *, 0x24) << 0x18, 0xFFFF);
        solid_rect_draw_xywh(0, 0, 0x1E0, 0x110, arg0);
    }
}
