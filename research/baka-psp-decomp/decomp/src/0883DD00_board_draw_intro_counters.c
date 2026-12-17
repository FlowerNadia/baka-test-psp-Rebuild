typedef struct {u8 pad[0x370];u8 *asset;} DrawAssets;
typedef struct {u8 pad[0x48];u8 a,b;u8 rest[0x134-0x4a];s32 handle;} DrawState;
extern DrawAssets sprite_resource_table;extern DrawState board_scene_state;
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),board_draw_framed_window(s16,s16,s32,s32),sprite_draw_id_at(s32,s16,s16,u16,s32),ui_draw_decimal_at(s32,s32,s32,s32,s32,s32,s32),text_block_draw_all(s32,s32,s32,s32);

static inline void first_digit(s32 py, s32 px, s32 alpha) {
    ui_draw_decimal_at(9, board_scene_state.a, px, py, alpha, 1, 6);
}

void board_draw_intro_counters(s16 x, s16 y, s32 a) {
    struct { s16 y; } pos;
    sprite_set_active_resource(55);
    texture_bind_with_offsets(sprite_resource_table.asset + 12, 0, 0);
    board_draw_framed_window(x, y, a, 4);
    sprite_draw_id_at(184, (s16)(x + 14), (s16)(y + 2), 65535, a);
    x += 66;
    pos.y = y + 42;
    first_digit(pos.y, x, a);
    ui_draw_decimal_at(9, board_scene_state.b, x, (s16)(y + 20), a, 1, 6);
    text_block_draw_all(board_scene_state.handle, 0, 0, a);
}