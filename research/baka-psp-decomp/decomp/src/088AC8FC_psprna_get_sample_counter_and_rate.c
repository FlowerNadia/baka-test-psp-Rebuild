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

s32 pspm_get_channel_input_samples(s32, M2C_UNK);                    /* extern */

void psprna_get_sample_counter_and_rate(void *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = pspm_get_channel_input_samples(M2C_FIELD(arg0, s32 *, 0x10), 0);
    *arg2 = 0xAC44;
}
