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

M2C_UNK board_free_scene_objects();                            /* extern */
M2C_UNK board_card_target_reset();                            /* extern */
M2C_UNK board_reset_sale_menu();                            /* extern */
M2C_UNK board_reset_intro();                            /* extern */
M2C_UNK board_init_turn_info(u8);                          /* extern */
M2C_UNK board_event_overlay_clear();                            /* extern */
M2C_UNK battle_clear_state();                            /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK fade_api;
extern M2C_UNK game_runtime_flags;
extern M2C_UNK board_scene_state;
extern M2C_UNK board_map_data;

void board_reset_scene(void) {
    board_free_scene_objects();
    memset(&board_scene_state, 0, 0x140);
    memset(&board_map_data, 0, 0x510);
    M2C_FIELD(&fade_api, M2C_UNK (**)(M2C_UNK), 0x1C)(M2C_FIELD(&fade_api, M2C_UNK (**)(M2C_UNK), 0x1C));
    if (M2C_FIELD(&game_runtime_flags, u8 *, 0x68) == 0) {
        board_init_turn_info(M2C_FIELD(&game_runtime_flags, u8 *, 0x68));
    }
    board_reset_sale_menu();
    board_event_overlay_clear();
    board_card_target_reset();
    battle_clear_state();
    board_reset_intro();
    M2C_FIELD(&board_scene_state, f32 *, 0x40) = 1.0f;
    M2C_FIELD(&board_scene_state, s8 *, 0x2C) = 0x19;
}
