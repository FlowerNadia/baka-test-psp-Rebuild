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

extern M2C_UNK D_08B0FEF8;

s32 battle_get_depleted_side(void) {
    if (M2C_FIELD(&D_08B0FEF8, s16 *, 0x25A) > 0) {
        if (M2C_FIELD(&D_08B0FEF8, s16 *, 0x21E) > 0) {
            return 0xFF;
        }
        return 0;
    }
    return 1;
}
