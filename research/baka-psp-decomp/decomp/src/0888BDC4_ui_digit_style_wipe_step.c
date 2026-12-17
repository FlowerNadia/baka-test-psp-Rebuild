typedef struct {
    s32 tex;
    s32 pad[5];
    u16 rect[4];
} Record32;

extern Record32 ui_digit_styles[64];
extern s32 ui_tile_wipe_step(s16 x, s16 y, s32 tex, u16 *rect, u16 end, u8 step, u8 mode);

s32 ui_digit_style_wipe_step(u16 id, s16 x, s16 y, u16 end, u8 step, u8 mode) {
    return ui_tile_wipe_step(x, y, ui_digit_styles[id].tex, ui_digit_styles[id].rect, end, step, mode);
}
