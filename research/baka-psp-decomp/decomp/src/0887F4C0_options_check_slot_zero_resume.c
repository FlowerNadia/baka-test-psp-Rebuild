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

s32 audio_channel_get_current_id(M2C_UNK);                         /* extern */
extern M2C_UNK system_save_live;
extern M2C_UNK options_scene_state;

void options_check_slot_zero_resume(void) {
    if ((M2C_FIELD(&system_save_live, u8 *, 0x15F4) != 0) && ((s32) M2C_FIELD(&options_scene_state, u16 *, 0xB8) < 0xA) && (audio_channel_get_current_id(0) != M2C_FIELD(&options_scene_state, u16 *, 0xB8))) {
        M2C_FIELD(&options_scene_state, s8 *, 0xBC) = 1;
    }
}
