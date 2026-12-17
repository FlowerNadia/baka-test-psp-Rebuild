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

M2C_UNK voice_play_group_for_character(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK sound_play_rotating_effect(M2C_UNK);                     /* extern */

s32 options_voice_cancel(void) {
    voice_play_group_for_character(0xFF, 0xFF);
    sound_play_rotating_effect(1);
    return -2;
}
