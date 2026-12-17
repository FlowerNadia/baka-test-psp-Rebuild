typedef struct {
    u32 w[5];
    f32 x, y;
    u32 z[3];
} Info40;

typedef struct {
    u8 zero;
    u8 enabled;
    s16 alpha;
    u8 index;
    s8 offset;
    u8 pad[6];
    u8 items[1];
} MenuSub;

typedef struct {
    u8 zero;
    u8 enabled;
    s16 alpha;
    u8 index;
    u8 pad[3];
    MenuSub sub;
} MenuRoot;

typedef struct {
    u8 *a;
    void *entries;
    void *indices;
    u32 count;
} ResTable;

typedef struct {
    u8 pad[3];
    u8 count;
} ObjEF040;

typedef struct {
    u8 pad[0x134];
    ObjEF040 *obj;
} GlobalEF040;

extern MenuRoot board_sale_menu_state;
extern u8 board_player_table[];
extern ResTable sprite_resource_table[];
extern GlobalEF040 board_scene_state;

extern u8 *board_get_turn_info(void);
extern Info40 *items_get_or_default(void *, u8);
extern u8 board_sale_visible_rows(void);
extern s32 board_tile_price(u8);
extern u8 board_tile_level_total(u8);
extern s32 board_player_sum_tile_levels(Info40 *);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *, s32, s32);
extern void sprite_draw_horizontal_strip_at(u16, u16, u16, u16, s32, s32);
extern void board_draw_panel(u8, s16, s16, u16, u16, s32);
extern void sprite_draw_id_at(u16, s16, s16, s32, s32);
extern void board_draw_row_cursor(s16, s16, u16, u16, s16, u8, s32);
extern void ui_scrollbar_update_thumb(s32, u8, u16, s32);
extern void ui_scrollbar_draw(u8, s16, s16, s32, s32);
extern u8 board_tile_level(u8, u8);
extern void ui_draw_decimal_at(s32, s32, s16, s16, u32, s32, s32);
extern void text_draw_block(void *, u8, s16, s16, u32);
extern void board_draw_sale_row_effects(void);
extern void board_draw_sale_comparison_panel(s32, s32, s32, s32, s32, s32, s32, s32, u32);

void board_draw_sale_menu(void) {
    MenuSub *sub = &board_sale_menu_state.sub;
    u8 *p98BC = board_get_turn_info();
    Info40 info = *items_get_or_default(board_player_table, p98BC[2]);
    s32 alpha = (sub->alpha * board_sale_menu_state.alpha) / 255;
    u32 color = (alpha << 24) | 0x00FFFFFF;

    if (board_sale_menu_state.enabled && sub->enabled && sub->alpha) {
        u8 item = sub->items[sub->index + sub->offset];
        u8 count = board_sale_visible_rows();
        s32 origin = info.w[0];
        s32 next = origin + board_tile_price(item);
        s32 size = board_player_sum_tile_levels(&info);
        s32 delta = size - board_tile_level_total(item);
        s16 rowY __attribute__((aligned(4))); s16 textY, textX, y;
        s16 px, py, barY;
        s32 i;

        sprite_set_active_resource(55);
        texture_bind_with_offsets(sprite_resource_table[55].a + 12, 0, 0);
        sprite_draw_horizontal_strip_at(3, 10, 10, 354, 0xFFFF, color);
        board_draw_panel(1, 10, 42, 354, 136, color);
        sprite_draw_horizontal_strip_at(94, 24, 56, 322, 0xFFFF, color);

        py = 58;
        rowY=py;
        px = 54;
        sprite_draw_id_at(86, px, rowY, 0xFFFF, color);
        px = 136;
        sprite_draw_id_at(84, px, rowY, 0xFFFF, color);
        px = 232;
        sprite_draw_id_at(87, px, rowY, 0xFFFF, color);
        px = 306;
        sprite_draw_id_at(85, px, rowY, 0xFFFF, color);

        px = 16;
        py = 79;
        board_draw_row_cursor(px, py, 318, 332, 22, sub->index, color);

        px = 364;
        barY = 76;
        ui_scrollbar_update_thumb(3, board_sale_menu_state.index, (u16)(sub->index + sub->offset), 0);
        ui_scrollbar_draw(3, px, barY, 0xFFFF, color);

        rowY = py;
        y = 80;
        textX = 296;
        textY = 81;
        for (i = 0; i < count; i++) {
            u8 id;
            u32 c;
            s16 x;
            s32 k, j;

            px = 26;
            if (i == sub->index) {
                sprite_draw_horizontal_strip_at(88, px, rowY, 310, 0xFFFF, color);
            } else {
                sprite_draw_horizontal_strip_at(91, px, rowY, 310, 0xFFFF, color);
            }
            c = (((((color & 0xFF000000) >> 24) * 144U) / 255U) << 24) | 0x00FFFFFF;
            id = board_sale_menu_state.sub.items[i + board_sale_menu_state.sub.offset];
            if (i == sub->index) {
                c = 0xFFFFFFFF;
            }
            {s32 width=board_tile_level_total(id)*8; s32 half=(80-width)>>1; u32 correction=(u32)half>>31; x=((s32)(correction-(u32)width+80U)>>1)+208;}
            for (k = 0; k < 4; k++) {
                for (j = 0; j < board_tile_level(id, (u8)k); j++) {
                    sprite_draw_id_at((u16)(k + 99), x, y, 0xFFFF, c);
                    x += 8;
                }
            }
            ui_draw_decimal_at(9, board_tile_price(id), textX, textY, c, 1, 6);
            textY += 22;
            rowY += 22;
            y += 22;
        }

        {
            s16 line = 56;
            for (i = 0; i < count + 1; i++) {
                px = 112;
                sprite_draw_id_at(97, px, line, 0xFFFF, color);
                px = 196;
                sprite_draw_id_at(97, px, line, 0xFFFF, color);
                px = 288;
                sprite_draw_id_at(97, px, line, 0xFFFF, color);
                line += 22;
            }
        }

        {
            s32 j;
            ObjEF040 *obj = board_scene_state.obj;
            for (j = 0; j < obj->count; j++) {
                if (j > 0) {
                    if (((j - 1) & 0xFF) / 2 == board_sale_menu_state.sub.index) {
                        text_draw_block(obj, (u8)j, 0, 0, color);
                    } else {
                        text_draw_block(obj, (u8)j, 0, 0, (((((color & 0xFF000000) >> 24) * 144U) / 255U) << 24) | 0x00FFFFFF);
                    }
                } else {
                    text_draw_block(obj, (u8)j, 0, 0, color);
                }
                obj = board_scene_state.obj;
            }
        }

        board_draw_sale_row_effects();
        sprite_set_active_resource(55);
        texture_bind_with_offsets(sprite_resource_table[55].a + 12, 0, 0);
        sprite_draw_horizontal_strip_at(115, 252, 232, 110, 0xFFFF, color);
        sprite_draw_id_at(83, 322, 234, 0xFFFF, color);
        sprite_draw_id_at(30, 270, 232, 0xFFFF, color);
        sprite_draw_horizontal_strip_at(115, 234, 253, 128, 0xFFFF, color);
        sprite_draw_id_at(82, 286, 256, 0xFFFF, color);
        sprite_draw_id_at(32, 252, 252, 0xFFFF, color);
        board_draw_sale_comparison_panel(10, 200, 192, 44, origin, next, board_player_sum_tile_levels(&info), delta, color);
        sprite_draw_id_at(130, 24, 216, 0xFFFF, color);
        sprite_draw_id_at(131, 24, 238, 0xFFFF, color);
    }
}