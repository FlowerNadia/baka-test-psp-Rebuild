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

extern M2C_UNK D_0896AC30;

s32 slot_has_character(s32 arg0, s32 arg1) {
    u8 temp_4;

    temp_4 = M2C_FIELD((((arg0 & 0xFF) << 7) + (u32)&D_0896AC30), u8 *, 0x2F);
    if ((temp_4 != 0xFF) && (temp_4 == (arg1 & 0xFF))) {
        return 1;
    }
    return 0;
}
