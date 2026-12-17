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

M2C_UNK rcv_stop(s32);                         /* extern */

void pspm_resampler_stop(void *arg0) {
    if (arg0 != NULL) {
        if (M2C_FIELD(arg0, s8 *, 1) != 0) {
            if (M2C_FIELD(arg0, s32 *, 0x24) == 1) {
                M2C_FIELD(arg0, s8 *, 1) = 0;
                return;
            }
            rcv_stop(M2C_FIELD(arg0, s32 *, 0x20));
            M2C_FIELD(arg0, s8 *, 1) = 0;
        }
    }
}
