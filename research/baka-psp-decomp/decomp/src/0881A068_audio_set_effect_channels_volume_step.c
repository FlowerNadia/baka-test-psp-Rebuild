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

M2C_UNK audio_set_channel_volume_step(M2C_UNK, s32);                /* extern */

void audio_set_effect_channels_volume_step(s32 arg0) {
    s32 temp_16;

    temp_16 = arg0 & 0xFF;
    audio_set_channel_volume_step(4, temp_16);
    audio_set_channel_volume_step(5, temp_16);
    audio_set_channel_volume_step(6, temp_16);
    audio_set_channel_volume_step(7, temp_16);
    audio_set_channel_volume_step(8, temp_16);
    audio_set_channel_volume_step(9, temp_16);
    audio_set_channel_volume_step(0xA, temp_16);
    audio_set_channel_volume_step(0xB, temp_16);
}
