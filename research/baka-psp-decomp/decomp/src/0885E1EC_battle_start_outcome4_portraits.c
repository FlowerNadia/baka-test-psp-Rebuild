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

M2C_UNK battle_start_portrait_crossfade(M2C_UNK, M2C_UNK);            /* extern */
extern M2C_UNK D_08B0FEF8;

void battle_start_outcome4_portraits(void) {
    if (M2C_FIELD(&D_08B0FEF8, u8 *, 5) == 0) {
        battle_start_portrait_crossfade(2, 3);
    } else if (M2C_FIELD(&D_08B0FEF8, u8 *, 5) == 1) {
        battle_start_portrait_crossfade(3, 2);
    }
    M2C_FIELD(&D_08B0FEF8, f32 *, 0x2A0) = 22.0f;
    M2C_FIELD(&D_08B0FEF8, f32 *, 0x2A4) = 60.0f;
}
