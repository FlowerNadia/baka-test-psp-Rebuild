typedef struct { s32 a, b; s16 x, y; } DrawPos;
typedef struct { u8 p[8]; u32 width; u8 q[20]; } DigitInfo;
extern DigitInfo ui_digit_styles[];
void ui_digit_draw_tile(u8, u8, DrawPos *);
void memset(void *, s32, s32);

void ui_number_draw_u32_columns(u8 id, u32 value, DrawPos *pos, u8 mode, u8 arg4) {
    u8 digits[8];
    DigitInfo *info = &ui_digit_styles[id];
    u32 divisor = 10000000;
    s32 count = arg4;
    s16 savedX = pos->x;
    s32 i;
    if (id < 64 && count < 9) {
        s32 clamp = value > 99999999;
        u32 ten = 10;
        if (clamp) value = 99999999;
        memset(digits, 0, 8);
        if (value == (u32)-1) {
            for (i = 0; i < 8; i++) digits[i] = ten;
        } else {
            for (i = 0; i < 8; i++) {
                digits[i] = value / divisor;
                value -= digits[i] * divisor;
                divisor /= ten;
            }
            if (mode != 3) {
                for (i = 0; i < 7; i++) {
                    if (digits[i] != 0) break;
                    digits[i] = 11;
                }
            }
            i = 8 - i;
            if (mode == 2) pos->x -= ((u32)(info->width * (count - i)) >> 1);
            else if (mode == 0) pos->x -= info->width * (count - i);
        }
        for (i = 8 - count; i < 8; i++) {
            if (digits[i] != 11) ui_digit_draw_tile(id, digits[i], pos);
            pos->x += info->width;
        }
        pos->x = savedX;
    }
}
