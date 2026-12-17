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

M2C_UNK cri_job_device_service(s32);                         /* extern */
extern M2C_UNK cri_read_devices;

void cri_read_devices_service(void) {
    cri_job_device_service(M2C_FIELD(&cri_read_devices, s32 *, 0));
    cri_job_device_service(M2C_FIELD(&cri_read_devices, s32 *, 4));
}
