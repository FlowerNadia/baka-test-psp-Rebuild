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

M2C_UNK asset_unregister_binder_prefix(M2C_UNK *);                   /* extern */
M2C_UNK asset_release_binding(M2C_UNK);                     /* extern */
M2C_UNK movie_destroy(s32);                         /* extern */
extern M2C_UNK game_heap_api;
extern M2C_UNK movie_volume_name;
extern s32 display_power_tick_enabled;
extern M2C_UNK movie_playback_state;

void movie_release_current(void) {
    asset_unregister_binder_prefix(&movie_volume_name);
    asset_release_binding(4);
    if (M2C_FIELD(&movie_playback_state, s32 *, 0xC) != 0) {
        movie_destroy(M2C_FIELD(&movie_playback_state, s32 *, 0xC));
    }
    if (M2C_FIELD(&movie_playback_state, s32 *, 0x94) != 0) {
        M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC)(M2C_FIELD(&movie_playback_state, s32 *, 0x94), M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC));
        M2C_FIELD(&movie_playback_state, s32 *, 0x94) = 0;
    }
    M2C_FIELD(&movie_playback_state, s32 *, 0xC) = 0;
    M2C_FIELD(&movie_playback_state, s8 *, 8) = 0;
    display_power_tick_enabled = 0;
}
