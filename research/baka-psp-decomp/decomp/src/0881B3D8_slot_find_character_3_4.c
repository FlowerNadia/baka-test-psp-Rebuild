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

s32 slot_has_character(M2C_UNK, s32);                    /* extern */

s32 slot_find_character_3_4(s32 arg0) {
    s32 temp_16;

    temp_16 = arg0 & 0xFF;
    if (slot_has_character(3, temp_16) == 0) {
        if (slot_has_character(4, temp_16) != 0) {
            return 4;
        }
        return 0;
    }
    return 3;
}
