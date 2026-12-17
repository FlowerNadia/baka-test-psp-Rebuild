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

M2C_UNK group7_anim_draw(M2C_UNK, M2C_UNK, M2C_UNK, s32, M2C_UNK); /* extern */
s32 render_get_vertex_depth(u8);                              /* extern */
extern M2C_UNK board_anim4_overlay_state;

void board_anim4_overlay_draw(void) {
    if (M2C_FIELD(&board_anim4_overlay_state, u8 *, 1) != 0) {
        group7_anim_draw(0, 0xA8, 0x20, render_get_vertex_depth(M2C_FIELD(&board_anim4_overlay_state, u8 *, 1)), -1);
    }
}
