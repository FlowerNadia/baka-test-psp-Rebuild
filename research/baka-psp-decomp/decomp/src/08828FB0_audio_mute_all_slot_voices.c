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

M2C_UNK mute_audio_slot_voices(s32);                         /* extern */

void audio_mute_all_slot_voices(void) {
    s32 var_16;

    var_16 = 0;
    do {
        mute_audio_slot_voices(var_16 & 0xFF);
        var_16 += 1;
    } while (var_16 < 0xC);
}
