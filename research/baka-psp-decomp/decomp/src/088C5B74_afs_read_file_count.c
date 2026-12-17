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

s32 libc_memcmp(void *, M2C_UNK *, M2C_UNK);      /* extern */
M2C_UNK adxf_enter();                            /* extern */
M2C_UNK adxf_leave();                            /* extern */
extern M2C_UNK D_0894E3E8;

s32 afs_read_file_count(void *arg0) {
    s32 var_17;

    var_17 = -4;
    adxf_enter();
    if (libc_memcmp(arg0, &D_0894E3E8, 3) == 0) {
        var_17 = M2C_FIELD(arg0, u8 *, 4) | (M2C_FIELD(arg0, u8 *, 5) << 8) | (M2C_FIELD(arg0, u8 *, 6) << 0x10) | (M2C_FIELD(arg0, u8 *, 7) << 0x18);
    }
    adxf_leave();
    return var_17;
}
