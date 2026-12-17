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

extern M2C_UNK game_heap_api;
extern M2C_UNK asset_load_state;

void asset_reset_load_steps(void) {
    if (M2C_FIELD(&asset_load_state, s32 *, 0xC) != 0) {
        M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC)(M2C_FIELD(&asset_load_state, s32 *, 0xC), M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC));
        M2C_FIELD(&asset_load_state, s32 *, 0xC) = 0;
    }
    if (M2C_FIELD(&asset_load_state, s32 *, 0x10) != 0) {
        M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC)(M2C_FIELD(&asset_load_state, s32 *, 0x10), M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC));
        M2C_FIELD(&asset_load_state, s32 *, 0x10) = 0;
    }
    if (M2C_FIELD(&asset_load_state, s32 *, 0x18) != 0) {
        M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC)(M2C_FIELD(&asset_load_state, s32 *, 0x18), M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC));
        M2C_FIELD(&asset_load_state, s32 *, 0x18) = 0;
    }
    M2C_FIELD(&asset_load_state, s8 *, 0) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 1) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 2) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 3) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 4) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 5) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 6) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 8) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 9) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 0x14) = 0;
    M2C_FIELD(&asset_load_state, s8 *, 0x15) = 0;
}
