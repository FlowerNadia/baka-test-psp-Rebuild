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

M2C_UNK asset_unregister_power_callback();                            /* extern */
M2C_UNK board_thread_manager_join_all();                            /* extern */
M2C_UNK adx_cancel_umd_wait();                            /* extern */
M2C_UNK sceKernelExitGame();                        /* extern */
M2C_UNK sceKernelWaitThreadEnd(s32, M2C_UNK);       /* extern */
extern s32 display_swap_thread_id;

s32 game_exit_callback(void) {
    if (display_swap_thread_id != -1) {
        sceKernelWaitThreadEnd(display_swap_thread_id, 0);
    }
    board_thread_manager_join_all();
    asset_unregister_power_callback();
    adx_cancel_umd_wait();
    sceKernelExitGame();
    return 0;
}
