/* m2c draft; psp-gcc-1.7.1 -O3 -G0. */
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

M2C_UNK cri_binder_finalize();                            /* extern */
M2C_UNK cri_decode_devices_shutdown();                            /* extern */
M2C_UNK cri_group_loader_shutdown();                            /* extern */
M2C_UNK cri_io_handle_pool_shutdown();                            /* extern */
M2C_UNK cri_loader_finalize();                            /* extern */
M2C_UNK cri_read_devices_shutdown();                            /* extern */
M2C_UNK cri_stdio_shutdown();                            /* extern */
M2C_UNK cri_writer_shutdown();                            /* extern */
M2C_UNK cri_service_shutdown();                            /* extern */
M2C_UNK cri_service_set_callback(M2C_UNK, M2C_UNK);            /* extern */

s32 cri_fs_shutdown_subsystems(void) {
    cri_service_set_callback(0, 5);
    cri_service_shutdown();
    cri_writer_shutdown();
    cri_stdio_shutdown();
    cri_binder_finalize();
    cri_group_loader_shutdown();
    cri_loader_finalize();
    cri_io_handle_pool_shutdown();
    cri_decode_devices_shutdown();
    cri_read_devices_shutdown();
    return 0;
}
