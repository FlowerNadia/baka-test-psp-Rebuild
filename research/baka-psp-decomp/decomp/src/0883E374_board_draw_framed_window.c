typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkC4B8;

extern u8 *sprite_resource_table[];
extern u16 D_0893C490[];
extern u16 D_0893C4A0[];
extern UnkC4B8 board_window_dimensions[];

extern void solid_rect_begin(u32, s32);
extern s32 sprite_get_height(u16);
extern s32 sprite_get_width(u16);
extern void solid_rect_draw_xywh(s16, s16, u16, u16, s32);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void sprite_draw_id_at(u16, s16, s16, s32, u32);
extern void sprite_draw_x_advance_at(u16, u16, s16, s16, s32, u32);
extern void sprite_draw_y_advance_at(u16, u16, s16, s16, s32, u32);
extern void sprite_draw_horizontal_strip_at(u16, u16, u16, u16, s32, u32);

void board_draw_framed_window(s16 x, s16 y, u32 color, u8 type) {
    u16 *table;
    u32 alpha;
    u32 bgColor;
    s16 curX;
    s16 curY;
    UnkC4B8 *info;

    alpha = (color & 0xFF000000) >> 24;
    table = D_0893C4A0;
    if (type == 0 || type == 1) {
        table = D_0893C490;
    }

    if (type == 0 || type == 1) {
        u32 a = (alpha * 0xFF) / 0xFF;
        u32 b = (((color & 0xFF0000) >> 16) * 0x11) / 0xFF;
        u32 g = (((color & 0xFF00) >> 8) * 0x34) / 0xFF;
        u32 r = ((color & 0xFF) * 0x62) / 0xFF;
        bgColor = (r << 16) | (a << 24);
        bgColor |= b;
        bgColor |= (g << 8);
    } else {
        bgColor = ((alpha * 0x90) / 0xFF) << 24;
    }

    solid_rect_begin(bgColor, 0xFFFF);
    curY = y + sprite_get_height(D_0893C490[0]);
    curX = x + sprite_get_width(D_0893C490[0]);
    info = &board_window_dimensions[type];
    solid_rect_draw_xywh(curX, curY, info->unk2, info->unk4, 0);

    sprite_set_active_resource(0x37);
    texture_bind_with_offsets(sprite_resource_table[0xDC] + 12, 0, 0);

    sprite_draw_id_at(table[0], x, y, 0xFFFF, color);
    curX = x + sprite_get_width(table[0]);
    sprite_draw_x_advance_at(table[1], info->unk0, curX, y, 0xFFFF, color);
    curX += info->unk0;
    sprite_draw_id_at(table[2], curX, y, 0xFFFF, color);
    curX += sprite_get_width(table[2]);
    sprite_draw_x_advance_at(table[3], info->unk6, curX, y, 0xFFFF, color);
    curX += info->unk6;
    sprite_draw_id_at(table[4], curX, y, 0xFFFF, color);

    curY = y + 0x12;
    sprite_draw_y_advance_at(table[5], info->unk4, x, curY, 0xFFFF, color);
    curX = info->unk2 + sprite_get_width(table[6]) + x;
    sprite_draw_y_advance_at(table[6], info->unk4, curX, curY, 0xFFFF, color);
    curY += info->unk4;
    sprite_draw_horizontal_strip_at(table[7], x, curY, info->unk2, 0xFFFF, color);
}
