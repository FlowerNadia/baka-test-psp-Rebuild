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

M2C_UNK slot_action_build_quad(M2C_UNK, M2C_UNK, s16, s16, s32); /* extern */
s32 slot_action_fade_color(u8, M2C_UNK, M2C_UNK, s32);       /* extern */
M2C_UNK render_draw_2d_triangle_strip(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_08958820;

void slot_action_draw_3_vertical_fade(void *arg0, void *arg1, s16 arg2, s16 arg3, s32 arg4) {
    s16 temp_16;
    s16 temp_17;

    temp_16 = arg2 + M2C_FIELD(arg0, u16 *, 8);
    temp_17 = arg3 + M2C_FIELD(arg1, u8 *, 2);
    slot_action_build_quad(3, 0, temp_16, temp_17, slot_action_fade_color(M2C_FIELD(arg1, u8 *, 1), 0xC, 0x20, arg4));
    render_draw_2d_triangle_strip(&D_08958820, 4);
}
