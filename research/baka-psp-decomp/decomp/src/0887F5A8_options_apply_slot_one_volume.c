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

M2C_UNK audio_set_channel_volume_step(s32, u8);                     /* extern */
M2C_UNK options_check_slot_one_resume(s32);                         /* extern */
extern M2C_UNK system_save_live;

void options_apply_slot_one_volume(void) {
    s32 temp_4;
    s32 var_17;

    var_17 = 1;
    do {
        audio_set_channel_volume_step(var_17 & 0xFF, M2C_FIELD(&system_save_live, u8 *, 0x15FE));
        var_17 += 1;
        temp_4 = var_17 < 2;
    } while (temp_4 != 0);
    options_check_slot_one_resume(temp_4);
}
