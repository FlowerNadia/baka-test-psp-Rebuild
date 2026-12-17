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

void battle_init_positions(void) {
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x230) = 0x74;
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x232) = 0x3C;
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x26C) = 0xC4;
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x26E) = 0x3C;
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x22C) = -0x24;
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x22E) = 0xC;
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x268) = 0x104;
    M2C_FIELD(&D_08B0FEF8, s16 *, 0x26A) = 0xC;
}
