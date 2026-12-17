/* m2c draft; psp-gcc-1.7.1 -O2 -G0. */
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

M2C_UNK cri_decode_device_service();                            /* extern */
s32 cri_atomic_exchange_s32(M2C_UNK *, M2C_UNK);              /* extern */
extern M2C_UNK cri_fs_decode_service_busy;

s32 cri_fs_service_decode_guarded(void) {
    if (cri_atomic_exchange_s32(&cri_fs_decode_service_busy, 1) != 1) {
        cri_decode_device_service();
        cri_atomic_exchange_s32(&cri_fs_decode_service_busy, 0);
    }
    return 0;
}
