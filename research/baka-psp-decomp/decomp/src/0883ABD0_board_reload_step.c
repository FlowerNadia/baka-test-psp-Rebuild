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

s32 board_load_assets_step(u8);                              /* extern */
M2C_UNK asset_reset_load_steps(u8);                          /* extern */
extern M2C_UNK scene_api;
extern M2C_UNK board_scene_state;

s32 board_reload_step(void) {
    M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x1C)(M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x1C));
    if (M2C_FIELD(&board_scene_state, u8 *, 0x10) == 0) {
        if (board_load_assets_step(M2C_FIELD(&board_scene_state, u8 *, 0x10)) != 0) {
            M2C_FIELD(&board_scene_state, u8 *, 0x10) = (u8) (M2C_FIELD(&board_scene_state, u8 *, 0x10) + 1);
        }
        return 0;
    }
    asset_reset_load_steps(M2C_FIELD(&board_scene_state, u8 *, 0x10));
    M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x18)(M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x18));
    M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x20)(M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x20));
    M2C_FIELD(&board_scene_state, u8 *, 0x10) = 0U;
    M2C_FIELD(&board_scene_state, s8 *, 0x2F) = 0;
    return 1;
}
