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

void split_index_by_21_and_scale_by_9(s32 arg0, s16 *arg1, s16 *arg2) {
    s32 temp_4;

    temp_4 = arg0 & 0xFFFF;
    *arg1 = (s16) (temp_4 / 21);
    *arg2 = temp_4 * 9;
}
