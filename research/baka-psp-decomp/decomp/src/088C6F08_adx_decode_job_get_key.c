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

void adx_decode_job_get_key(void *arg0, u16 *arg1, u16 *arg2, u16 *arg3) {
    *arg1 = M2C_FIELD(arg0, u16 *, 0x34);
    *arg2 = M2C_FIELD(arg0, u16 *, 0x36);
    *arg3 = M2C_FIELD(arg0, u16 *, 0x38);
}
