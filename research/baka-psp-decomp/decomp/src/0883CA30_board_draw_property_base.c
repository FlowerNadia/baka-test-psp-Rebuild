typedef struct {
    u8 pad[0x40];
    f32 scale;
} RS;

extern s32 sprite_resource_table[];
extern RS board_scene_state;

extern u8 board_tile_id(u8);
extern u8 board_tile_group(u8);
extern u8 board_tile_owner(u8);
extern void board_bind_texture_entry(u16);
extern void sprite_draw_centered_scale(u16, u16, u16, s32, s32, f32);
extern u8 board_find_group_owner(u8);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(s32, s32, s32);
extern s32 board_tile_level_total(u8);
extern s32 board_tile_level(u8, u8);
extern void sprite_draw_id_at(u16, s16, s16, s32, u32);
extern s32 board_tile_price(u8);
extern void ui_draw_decimal_at(u8, s32, s16, s16, u32, u8, u8);

void board_draw_property_base(u16 arg0, s16 x, s16 y, u32 color) {
    u8 id = (u8)arg0;
    u8 v;
    s16 dx, dy;
    s32 nx, ny;

    board_tile_id(id);
    v = board_tile_group(id);
    if (board_tile_owner(id) >= 0xFF) {
        board_bind_texture_entry(v * 5);
    } else {
        board_bind_texture_entry(v * 5 + board_tile_owner(id) + 1);
    }
    dx = (board_scene_state.scale * 128.0f - 128.0f) * 0.5f;
    dy = (board_scene_state.scale * 64.0f - 64.0f) * 0.5f;

    nx = x + dx;
    ny = y + dy;
    sprite_draw_centered_scale(1, nx, ny, 0xFFFF, -1, board_scene_state.scale);

    if (board_find_group_owner(v) != 0xFF) {
        u32 ox = board_scene_state.scale * 16.0f;
        u32 oy = board_scene_state.scale * 3.0f;
        sprite_set_active_resource(0x4E);
        texture_bind_with_offsets(sprite_resource_table[0x4E * 4] + 12, 1, 1);
        nx += ox;
        ny += oy;
        sprite_draw_centered_scale(0x158, nx, ny, 0xFFFF, -1, board_scene_state.scale);
    }

    if (board_scene_state.scale == 1.0f) {
        s32 i, j;
        s16 off = (10 - board_tile_level_total(id)) * 4 + 0x18;
        s16 sx = x + off;
        sprite_set_active_resource(0x37);
        texture_bind_with_offsets(sprite_resource_table[0x37 * 4] + 12, 0, 0);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < board_tile_level(id, i); j++) {
                s32 sy = y + 0x20;
                sprite_draw_id_at(i + 0x63, sx, sy, 0xFFFF, color);
                sx += 8;
            }
        }
        sprite_draw_id_at(0x96, x + 0x2D, y + 0x28, 0xFFFF, color);
    }

    if (board_scene_state.scale == 1.0f) {
        ui_draw_decimal_at(8, board_tile_price(id), x + 0x3B, y + 0x2A, color, 0, 6);
    }
}
