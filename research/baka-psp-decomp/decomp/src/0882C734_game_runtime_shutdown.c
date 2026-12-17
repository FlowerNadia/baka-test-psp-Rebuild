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

M2C_UNK sceKernelDeleteMutex(s32);             /* extern */
M2C_UNK audio_shutdown_playback();                            /* extern */
M2C_UNK audio_unregister_stream_banks();                            /* extern */
M2C_UNK asset_io_shutdown(M2C_UNK);                     /* extern */
M2C_UNK gu_terminate();                            /* extern */
M2C_UNK audio_stop_mixer_thread();                            /* extern */
M2C_UNK audio_release_channels();                            /* extern */
M2C_UNK sceKernelDeleteSema(s32);                   /* extern */
M2C_UNK sceKernelWaitThreadEnd(s32, M2C_UNK);       /* extern */
M2C_UNK sceUtilityUnloadModule(M2C_UNK);            /* extern */
extern M2C_UNK asset_file_callbacks;
extern M2C_UNK pad_api;
extern M2C_UNK game_heap_api;
extern M2C_UNK media_playback_api;
extern M2C_UNK display_state;
extern s32 display_swap_thread_id;

void game_runtime_shutdown(void) {
    gu_terminate();
    audio_unregister_stream_banks();
    M2C_FIELD(&asset_file_callbacks, M2C_UNK (**)(M2C_UNK), 0x10)(M2C_FIELD(&asset_file_callbacks, M2C_UNK (**)(M2C_UNK), 0x10));
    M2C_FIELD(&pad_api, M2C_UNK (**)(M2C_UNK), 8)(M2C_FIELD(&pad_api, M2C_UNK (**)(M2C_UNK), 8));
    M2C_FIELD(&media_playback_api, M2C_UNK (**)(M2C_UNK), 0x40)(M2C_FIELD(&media_playback_api, M2C_UNK (**)(M2C_UNK), 0x40));
    audio_shutdown_playback();
    asset_io_shutdown(1);
    M2C_FIELD(&game_heap_api, M2C_UNK (**)(M2C_UNK), 0x20)(M2C_FIELD(&game_heap_api, M2C_UNK (**)(M2C_UNK), 0x20));
    if (M2C_FIELD(&display_state, s32 *, 0x10) != -1) {
        sceKernelDeleteMutex(M2C_FIELD(&display_state, s32 *, 0x10));
    }
    if (M2C_FIELD(&display_state, s32 *, 0xC) != -1) {
        sceKernelDeleteSema(M2C_FIELD(&display_state, s32 *, 0xC));
    }
    if (display_swap_thread_id != -1) {
        sceKernelWaitThreadEnd(display_swap_thread_id, 0);
    }
    audio_stop_mixer_thread();
    audio_release_channels();
    sceUtilityUnloadModule(0x303);
    sceUtilityUnloadModule(0x300);
}
