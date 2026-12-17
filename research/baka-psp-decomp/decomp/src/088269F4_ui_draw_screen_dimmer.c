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

M2C_UNK solid_rect_begin(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK solid_rect_draw_xywh(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK gu_set_blend_func(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

void ui_draw_screen_dimmer(s32 arg0) {
    solid_rect_begin(0x80000000, 0xFFFF);
    solid_rect_draw_xywh(0, 0, 0x1E0, 0x110, arg0);
    gu_set_blend_func(0, 0, 5, 0, 0);
}
