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

extern M2C_UNK texture_strip_480_state;

void texture_strip_480_set_position(s16 arg0, s16 arg1) {
    M2C_FIELD(&texture_strip_480_state, s16 *, 0x10) = arg0;
    M2C_FIELD(&texture_strip_480_state, s16 *, 0x12) = arg1;
}
