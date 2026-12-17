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

M2C_UNK adxf_close_internal(s32);                         /* extern */
extern s32 D_08AE5AEC;
extern s32 D_08B23AA0;
extern s32 D_08B23AA4;

void adxf_release_partition_reader(void) {
    adxf_close_internal(D_08B23AA4);
    D_08B23AA4 = 0;
    D_08B23AA0 = 0;
    D_08AE5AEC = 0;
}
