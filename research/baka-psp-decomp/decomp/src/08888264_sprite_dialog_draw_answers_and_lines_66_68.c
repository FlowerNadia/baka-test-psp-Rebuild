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

M2C_UNK sprite_dialog_draw_lines_66_68(M2C_UNK, M2C_UNK, s32);       /* extern */
M2C_UNK confirm_dialog_draw_answers(M2C_UNK, M2C_UNK, s32);       /* extern */

void sprite_dialog_draw_answers_and_lines_66_68(s32 arg0) {
    confirm_dialog_draw_answers(0xA6, 0x9F, arg0);
    sprite_dialog_draw_lines_66_68(0x89, 0x75, arg0);
}
