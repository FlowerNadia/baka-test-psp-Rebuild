typedef struct {
    s16 timer;
    u8 pad[10];
} Item516;
typedef struct {
    u8 state, pad1[3];
    s16 phase;
    u8 pad6[2];
    u8 sub[0x2A4];
    Item516 items[6];
} Display516;
typedef struct { u8 *resource; u8 pad[12]; } Resource516;
typedef struct { u8 pad[12]; f32 (*ease)(u8); } Ease516;
typedef struct { u8 pad[0x46]; u8 selected; } Global516;
typedef struct { u32 pad, value; } Text516;

extern Display516 lap_bonus_screen;
extern Resource516 sprite_resource_table[];
extern Ease516 D_0893C00C;
extern Global516 board_scene_state;
extern u8 board_player_table[];
extern Text516 board_event_overlay_state;

extern u8 *items_get_or_default(void *, u8);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void sprite_draw_tile_at(s32, u32, s32, s32, s32, s32);
extern void sprite_draw_id_at(u16, s16, s16, s32, s32);
extern void board_draw_panel(s32, s32, s32, s32, s32, s32);
extern void ui_draw_decimal_at(s32, u32, s32, s32, s32, s32, s32);
extern void text_block_draw_all(void *, s32, s32, s32);

void board_lap_bonus_overlay_draw(void) {
    Display516 *base = &lap_bonus_screen;
    u32 packed = 0x00A60036;
    u8 level = items_get_or_default(board_player_table, board_scene_state.selected)[4];
    s16 x = 102;
    s32 i;
    for (i = 0; i < 6; i++) {
        s16 t = base->items[i].timer;
        s16 y;
        s32 sprite;
        if (t >= 110) {
            break;
        }
        y = 130 - (s32)(D_0893C00C.ease((u8)t) * 20.0f);
        if (i == 0 || i == 1) {
            sprite = 279;
            if (i == 0) {
                if (level / 10 <= 0) {
                    x += 22;
                    continue;
                }
                packed = (level / 10) * 46 + 0x1CA0000;
            } else if (i == 1) {
                packed = (level % 10) * 46 + 0x1CA0000;
            }
        } else {
            sprite = 278;
            packed = 0x00A60036 + (i - 2) * 56;
        }
        sprite_set_active_resource(74);
        texture_bind_with_offsets(sprite_resource_table[74].resource + 12, 0, 0);
        sprite_draw_tile_at(sprite, packed, x, y, 0xFFFF, -1);
        if (base->state == 2) {
            s32 color;
            sprite_set_active_resource(75);
            texture_bind_with_offsets(sprite_resource_table[75].resource + 12, 0, 0);
            color = ((s16)(s32)(D_0893C00C.ease((u8)base->phase) * 255.0f * 0.8f) << 24) | 0x00FFFFFF;
            sprite_draw_tile_at(sprite, packed, x, y, 0xFFFF, color);
        }
        if (i == 0 || i == 1) {
            x += 44;
        } else {
            x += 54;
        }
    }
    sprite_set_active_resource(55);
    texture_bind_with_offsets(sprite_resource_table[55].resource + 12, 0, 0);
    board_draw_panel(0, 160, 184, 144, 34, -1);
    sprite_draw_id_at(150, 220, 212, 0xFFFF, -1);
    ui_draw_decimal_at(8, board_event_overlay_state.value, 232, 214, -1, 0, 6);
    text_block_draw_all(base->sub, 0, 0, -1);
}
