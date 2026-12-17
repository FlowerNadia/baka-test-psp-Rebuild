extern u8 board_scene_state[], board_player_table[], D_00240082, D_00FFFFFF;
extern void sprite_draw_horizontal_strip_at(s32, s32, s32, s32, s32, u32);
extern void *items_get_or_default(void *, u8);
extern s32 board_command_is_enabled(u8);
extern void sprite_draw_tile_at(s32, u32, s16, s16, s32, u32);

static inline s32 eq_u8(s32 v, u8 c) {
    return v == c;
}

void board_draw_command_rows(s32 x, s16 y, u32 color) {
    u32 dim = (((color & 0xff000000) >> 25) << 24) | (color & (u32)&D_00FFFFFF);
    s16 yy = y;
    s32 i = 0;
    s32 mask = 65535;
    s32 xx;
    s16 tx;
    void *list;
    u8 *state;
    u32 text;
    x = (s16)x;
    xx = (x + 6) & 65535;
    tx = x + 8;
    list = board_player_table;
    state = board_scene_state;
    text = (u32)&D_00240082;
    do {
        s32 selected = state[0x29];
        s32 ly = (yy + 20) & 65535;
        s16 ty = yy + 22;
        u32 str;
        if (i == selected) {
            sprite_draw_horizontal_strip_at(88, xx, ly, 56, mask, color);
        } else {
            sprite_draw_horizontal_strip_at(91, xx, ly, 56, mask, color);
        }
        if (eq_u8(((u8 *)items_get_or_default(list, state[0x46]))[12], 12)) {
            if (i == 0) {
                str = 0x520196;
                goto draw;
            }
        }
        str = text;
    draw:
        if (board_command_is_enabled((u8)i)) {
            sprite_draw_tile_at(8, str, tx, ty, mask, color);
        } else {
            sprite_draw_tile_at(8, str, tx, ty, mask, dim);
        }
        yy += 16;
        i++;
        text += 0xc0000;
    } while (i < 5);
}
