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

extern M2C_UNK dialogue_tile_sizes;

void dialogue_set_tile_size(s32 arg0, s32 arg1) {
    M2C_FIELD(&dialogue_tile_sizes, s16 *, 4) = (s16) (arg0 & 0xFFFF);
    M2C_FIELD(&dialogue_tile_sizes, s16 *, 6) = (s16) (arg1 & 0xFFFF);
}
