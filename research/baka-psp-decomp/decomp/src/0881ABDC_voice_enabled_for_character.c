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

s32 voice_clamp_character_index(s32);                             /* extern */
extern M2C_UNK system_save_live;

s32 voice_enabled_for_character(s32 arg0) {
    s32 var_4;

    var_4 = voice_clamp_character_index(arg0 & 0xFF);
    if (var_4 >= 0xD) {
        var_4 = 0xD;
    }
    if ((var_4 < 0xE) && (M2C_FIELD(&system_save_live, u8 *, 0x15F6) != 0) && ((M2C_FIELD(&system_save_live, u8 *, 0x15F8) == 0) || ((M2C_FIELD(&system_save_live, u8 *, 0x15F8) == 2) && (M2C_FIELD((var_4 + (s32)&system_save_live), u8 *, 0x1600) != 0)))) {
        return 1;
    }
    return 0;
}
