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

s32 pspm_get_free_samples(void *arg0) {
    void **temp_4;
    void *temp_6;

    temp_4 = M2C_FIELD(arg0, void ***, 0x14);
    temp_6 = *temp_4;
    return M2C_FIELD(temp_6, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_4, 0, temp_6) >> 1;
}
