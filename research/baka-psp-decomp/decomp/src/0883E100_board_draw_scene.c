/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK sprite_set_active_resource(M2C_UNK);                     /* extern */
M2C_UNK sprite_draw_id_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK scenario_draw_edge_sprites(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK render_set_vertex_depth(M2C_UNK);                     /* extern */
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK render_prepare_untextured_2d(s16);                         /* extern */
M2C_UNK board_draw_card_target_prompt();                            /* extern */
M2C_UNK board_draw_card_target_highlight();                            /* extern */
M2C_UNK board_draw_background_chunks();                            /* extern */
M2C_UNK board_draw_map_links();                            /* extern */
M2C_UNK board_draw_players();                            /* extern */
M2C_UNK board_draw_remaining_moves(M2C_UNK);                     /* extern */
M2C_UNK board_draw_map_animations();                            /* extern */
M2C_UNK board_draw_tile_layers();                            /* extern */
M2C_UNK exam_draw(s32);                         /* extern */
M2C_UNK board_draw_tile_popup(void *, M2C_UNK);             /* extern */
M2C_UNK board_draw_wheel_models();                            /* extern */
M2C_UNK board_draw_wheel_overlay();                            /* extern */
M2C_UNK board_draw_sale_menu();                            /* extern */
M2C_UNK board_intro_draw();                            /* extern */
M2C_UNK board_tile_menu_draw();                            /* extern */
M2C_UNK board_event_overlay_draw();                            /* extern */
M2C_UNK board_round_event_draw_dialog(s32);                         /* extern */
M2C_UNK text_block_draw_all(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK card_use_draw_prompt(s32, M2C_UNK);                /* extern */
M2C_UNK card_use_draw_tile_prompt(s32, M2C_UNK);                /* extern */
M2C_UNK card_draw_render(s32);                         /* extern */
s32 board_reaction_is_ready(s32);                             /* extern */
M2C_UNK board_dialogue_draw(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK battle_draw();                            /* extern */
M2C_UNK board_draw_info_panel(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK board_draw_command_window(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK board_draw_options_window(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK board_draw_player_sidebar(s32);                         /* extern */
M2C_UNK texture_draw_strip_480_tinted(s32);                         /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK board_scene_state;

void board_draw_scene(void) {
    if (M2C_FIELD(&board_scene_state, u8 *, 0x13) != 0) {
        render_set_vertex_depth(0);
        board_draw_background_chunks();
        board_draw_map_animations();
        board_draw_map_links();
        if (M2C_FIELD(&board_scene_state, s16 *, 0x3E) != 0) {
            render_prepare_untextured_2d(M2C_FIELD(&board_scene_state, s16 *, 0x3E));
            texture_draw_strip_480_tinted(M2C_FIELD(&board_scene_state, s16 *, 0x3E) << 0x18);
        }
        board_draw_tile_layers();
        board_draw_players();
        if (M2C_FIELD(&board_scene_state, u8 *, 0x22) == 2) {
            board_draw_tile_popup((char *)&board_scene_state + 0x114, -1);
        }
        board_draw_card_target_prompt();
        if (M2C_FIELD(&board_scene_state, s32 *, 0x12C) != 0) {
            card_use_draw_tile_prompt(M2C_FIELD(&board_scene_state, s32 *, 0x12C), -1);
        }
        board_draw_remaining_moves(-1);
        board_event_overlay_draw();
        if ((M2C_FIELD(&board_scene_state, s32 *, 0x7C) != 0) && (board_reaction_is_ready(M2C_FIELD(&board_scene_state, s32 *, 0x7C)) == 0)) {
            board_draw_info_panel(M2C_FIELD(&board_scene_state, s32 *, 0x7C), 0xA, 0x90, -1);
        }
        if (M2C_FIELD(&board_scene_state, u8 *, 0x31) == 0) {
            board_draw_command_window(0xA, 0xA, -1);
            board_draw_options_window(0x2E, 0x20, -1);
        }
        if (M2C_FIELD(&board_scene_state, s32 *, 0xC4) != 0) {
            exam_draw(M2C_FIELD(&board_scene_state, s32 *, 0xC4));
        }
        if ((M2C_FIELD(&board_scene_state, s32 *, 0xC8) != 0) && (board_reaction_is_ready(M2C_FIELD(&board_scene_state, s32 *, 0xC8)) == 0)) {
            board_draw_player_sidebar(M2C_FIELD(&board_scene_state, s32 *, 0xC8));
        }
        if (M2C_FIELD(&board_scene_state, u8 *, 0x2E) != 0) {
            text_block_draw_all(M2C_FIELD(&board_scene_state, s32 *, 0x130), 0xF0, 0xA2, -1);
        }
        if (M2C_FIELD(&board_scene_state, s32 *, 0x58) != 0) {
            board_round_event_draw_dialog(M2C_FIELD(&board_scene_state, s32 *, 0x58));
        }
        board_draw_card_target_highlight();
        board_tile_menu_draw();
        board_draw_sale_menu();
        board_intro_draw();
        battle_draw();
        render_set_vertex_depth(1);
        board_draw_wheel_models();
        render_set_vertex_depth(0xFFFA);
        board_draw_wheel_overlay();
        if (M2C_FIELD(&board_scene_state, s32 *, 0x128) != 0) {
            card_draw_render(M2C_FIELD(&board_scene_state, s32 *, 0x128));
        }
        if (M2C_FIELD(&board_scene_state, s32 *, 0x12C) != 0) {
            card_use_draw_prompt(M2C_FIELD(&board_scene_state, s32 *, 0x12C), -1);
        }
        board_dialogue_draw(-1, 0xFFFA);
        if (M2C_FIELD(&board_scene_state, u8 *, 0x28) != 0) {
            sprite_set_active_resource(0x37);
            texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x370) + 0xC, 0, 0);
            if ((s32) M2C_FIELD(&board_scene_state, u16 *, 0x3C) < 0x4C) {
                sprite_draw_id_at(0x137, 0xCE, 0x82, 0xFFFF, -1);
            }
        }
        if (M2C_FIELD(&board_scene_state, u8 *, 0x31) != 0) {
            scenario_draw_edge_sprites(0xFF, 0);
        }
    }
}
