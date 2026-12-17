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

u64 adxstmf_get_path_size64(s32);                             /* extern */
M2C_UNK adxf_enter();                            /* extern */
M2C_UNK adxf_leave();                            /* extern */

u64 adxf_get_path_size64(s32 arg0) {
    u32 temp_17;
    u64 temp_16;
    u64 temp_ret;

    adxf_enter();
    temp_ret = adxstmf_get_path_size64(arg0);
    temp_16 = temp_ret;
    temp_17 = (u32) temp_ret;
    adxf_leave();
    return temp_16;
}
