extern u8 D_30FFFFFF[], D_00FFFFFF[];
typedef struct { u8 pad[0x1a0]; u8 *res; } DrawRes;
extern DrawRes sprite_resource_table;
void sprite_set_active_resource(s32);
void texture_bind_with_offsets(void *, s32, s32);
void sprite_draw_x_advance_at(s32, s32, s32, s32, s32, s32);
s32 sprite_get_height(s32);
void sprite_draw_resized_at(s32, s32, s32, s32, s32, s32);
void sprite_draw_nine_slice(s32, s32, s32, s16, s16, s32);
void sprite_draw_id_at(s32, s16, s16, s32, s32);
void ui_draw_two_digits_at(s32, s32, s16, s16, s32, s32);
void extras_gallery_draw_title_row(u8, u8, s16, s16, s32);
s32 extras_gallery_row_x(s16);
void extras_gallery_draw_thumbnail(u8, s16, s16, s32);
void extras_gallery_draw_owned_total(u8, s32, s16, s16, s32);
void solid_rect_begin(s32, s32);
void solid_rect_draw_xywh(s16, s16, s32, s32, s32);

static inline s32 cap(u16 id, s16 x, s16 h, s32 y, s32 color) {
    sprite_draw_x_advance_at((u16)id, x, h, y, 65535, color);
    return sprite_get_height((u16)id);
}
static inline void frame(u16 id, u16 width, s16 x, s16 h, s16 y, s32 color) {
    s16 yy = y;
    yy += cap((u16)id, x, h, yy, color);
    sprite_draw_resized_at((u16)(id + 1), x, (u16)width, h, (u16)yy, color);
    yy += width;
    sprite_draw_x_advance_at((u16)(id + 2), x, h, yy, 65535, color);
}
static inline void box(u16 id, s16 x, s16 y, u16 width, u16 height, s32 color) {
    sprite_draw_nine_slice((u16)id, width, height, (s16)x, (s16)y, color);
}

void extras_gallery_draw_item(u8 a, u8 b, u8 mode, s16 y, u16 width, s32 color) {
    s16 ypos = y;
    s16 half = (s16)(width >> 1);
    u16 w = width + 48;
    u16 id;
    s32 x;
    u16 icon;
    s16 yy, xx, dy, t;
    s32 tx, ty;
    u32 fade;
    s16 finaly = 0, finalx;

    sprite_set_active_resource(26);
    texture_bind_with_offsets(sprite_resource_table.res + 12, 0, 0);
    id = 77;
    if (mode) id = 74;
    frame((u16)id, w, 408, 78, ypos, color);
    x = extras_gallery_row_x(ypos);
    ypos += half;
    icon = 65;
    if (mode) icon = 56;
    t = x + 120;
    dy = ypos + 6;
    box(icon, t, dy, 274, 36, color);
    xx = x + 128;
    yy = ypos + 16;
    sprite_draw_id_at(48, xx, yy, 65535, color);
    tx = x + 150;
    ui_draw_two_digits_at(21, b + 1, (s16)tx, yy, color, 3);
    ty = ypos + 30;
    extras_gallery_draw_title_row(a, b, xx, (s16)ty, color);
    sprite_set_active_resource(26);
    texture_bind_with_offsets(sprite_resource_table.res + 12, 0, 0);
    tx = x + 32;
    box(icon, (s16)tx, dy, 68, 36, color);
    t = x + 34;
    ty = ypos + 8;
    finalx = t;
    finaly = ty;
    extras_gallery_draw_thumbnail(b, finalx, finaly, color);
    if (mode == 0) {
        if (x >= 86) fade = (u32)D_30FFFFFF;
        else fade = (((x * 48 - 3744) / 8) & 255) << 24 | (u32)D_00FFFFFF;
        solid_rect_begin(fade, 65535);
        solid_rect_draw_xywh(finalx, finaly, 80, 48, 5);
    }
    sprite_set_active_resource(26);
    texture_bind_with_offsets(sprite_resource_table.res + 12, 0, 0);
    extras_gallery_draw_owned_total(b, 0, (s16)(finalx + 38), (s16)(finaly + 38), color);
}