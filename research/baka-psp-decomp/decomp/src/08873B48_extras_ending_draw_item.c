typedef struct {
    u8 pad[0x1E0];
    u8 *panel;
} DrawGlobals;

extern DrawGlobals sprite_resource_table;
extern u8 D_30FFFFFF[], D_00FFFFFF[];

extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void sprite_draw_x_advance_at(u16, s32, s32, s16, s32, s32);
extern s32 sprite_get_height(u16);
extern void sprite_draw_resized_at(u16, s32, u16, s32, u16, s32);
extern void sprite_draw_nine_slice(s32, s32, s32, s32, s32, s32);
extern void extras_ending_draw_title_row(u8, u8, s16, s16, s32);
extern void extras_ending_draw_thumbnail(u8, s16, s16, s32);
extern s32 extras_ending_row_x(s16);
extern void solid_rect_begin(s32, s32);
extern void solid_rect_draw_xywh(s16, s16, s32, s32, s32);

static inline void paneldraw(u16 id, s32 w, s32 h, s16 x, s16 y, s32 color) {
    sprite_draw_nine_slice(id, w, h, x, y, color);
}

static inline void drawframe(s32 id, s16 x, s16 height, s16 y, u16 width, s32 color) {
    s16 cy = y;
    u16 sprite = id;
    sprite_draw_x_advance_at(sprite, x, height, cy, 65535, color);
    cy = cy + sprite_get_height(sprite);
    sprite_draw_resized_at((u16)(id + 1), x, width, height, (u16)cy, color);
    cy = cy + width;
    sprite_draw_x_advance_at((u16)(id + 2), x, height, cy, 65535, color);
}

void extras_ending_draw_item(u8 a, u8 b, u8 flag, s32 arg3, u16 width, s32 color) {
    s16 y = 0;
    s16 half = 0;
    u16 total;
    s32 id, x, color2;
    u16 panel;
    s16 cy, y6, x2, y2, px;
    s32 tx, ty;
    s32 height = 36;

    y = arg3;
    half = (u16)width >> 1;
    total = width + 48;
    sprite_set_active_resource(30);
    texture_bind_with_offsets(sprite_resource_table.panel + 12, 0, 0);
    id = 158;
    if (flag) id = 155;
    drawframe((u16)id, 408, 78, y, total, color);
    x = extras_ending_row_x(y);
    cy = y + half;
    panel = 146;
    if (flag) panel = 137;
    px = x + 120;
    y6 = cy + 6;
    paneldraw(panel, 274, height, px, y6, color);
    tx = x + 134;
    extras_ending_draw_title_row(a, b, (s16)tx, (ty = cy + 24, (s16)ty), color);
    sprite_set_active_resource(30);
    texture_bind_with_offsets(sprite_resource_table.panel + 12, 0, 0);
    tx = x + 32;
    paneldraw(panel, 68, height, (s16)tx, y6, color);
    x2 = x + 34;
    ty = cy + 8;
    y2 = ty;
    extras_ending_draw_thumbnail(b, x2, y2, color);
    if (!flag) {
        if (x >= 86) color2 = (s32)D_30FFFFFF;
        else color2 = ((u8)((x * 48 - 3744) / 8) << 24) | (s32)D_00FFFFFF;
        solid_rect_begin(color2, 65535);
        solid_rect_draw_xywh(x2, y2, 80, 48, 5);
    }
}
