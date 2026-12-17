/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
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

void window_get_inner_size(void *arg0, s16 *arg1, s16 *arg2) {
    void *temp_4;

    temp_4 = M2C_FIELD(arg0, void **, 0x24);
    *arg1 = M2C_FIELD(temp_4, s16 *, 8) - M2C_FIELD(temp_4, s16 *, 4);
    *arg2 = M2C_FIELD(temp_4, s16 *, 0x22) - M2C_FIELD(temp_4, s16 *, 0x12);
}
