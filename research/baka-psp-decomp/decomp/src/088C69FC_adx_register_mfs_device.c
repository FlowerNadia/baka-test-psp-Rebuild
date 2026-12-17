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

M2C_UNK cvfs_add_device(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK cvfs_set_error_callback(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_0894E6A0;
extern M2C_UNK adx_forward_device_error;
extern M2C_UNK mfci_get_device_interface;

void adx_register_mfs_device(void) {
    cvfs_set_error_callback(&adx_forward_device_error, 0);
    cvfs_add_device(&D_0894E6A0, &mfci_get_device_interface, 0);
}
