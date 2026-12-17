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

M2C_UNK asset_reset_load_steps();                            /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK scene_api;
extern M2C_UNK fade_api;
extern M2C_UNK D_0893C00C;
extern M2C_UNK title_scene_state;

void scene_2_enter(void) {
    M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x24)(M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x24));
    memset(&title_scene_state, 0, 0xC8);
    M2C_FIELD(&fade_api, M2C_UNK (**)(M2C_UNK), 0x1C)(M2C_FIELD(&fade_api, M2C_UNK (**)(M2C_UNK), 0x1C));
    asset_reset_load_steps();
    M2C_FIELD(&D_0893C00C, M2C_UNK (**)(s32, M2C_UNK), 0x14)(M2C_FIELD(&D_0893C00C, s32 (**)(M2C_UNK), 0x50)(M2C_FIELD(&D_0893C00C, s32 (**)(M2C_UNK), 0x50)), M2C_FIELD(&D_0893C00C, M2C_UNK (**)(s32, M2C_UNK), 0x14));
}
