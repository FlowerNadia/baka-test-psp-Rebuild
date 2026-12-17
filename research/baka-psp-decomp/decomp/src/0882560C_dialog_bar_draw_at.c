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

M2C_UNK sprite_draw_horizontal_strip_at(M2C_UNK, s32, s32, s32, s32, s32, s32, s32); /* extern */

void dialog_bar_draw_at(s32 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_6;

    temp_6 = arg3 & 0xFFFF;
    if ((arg0 & 0xFF) < 2) {
        sprite_draw_horizontal_strip_at(3, arg1 & 0xFFFF, arg2 & 0xFFFF, temp_6, arg4, arg5, temp_6, arg4);
    }
}
