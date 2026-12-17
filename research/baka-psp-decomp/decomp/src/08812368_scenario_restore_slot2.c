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

s32 slot_prepare_and_show(M2C_UNK, u16, M2C_UNK);           /* extern */
M2C_UNK slot_set_target_anim_mode(M2C_UNK, u8);                 /* extern */
M2C_UNK slot_set_speech_mode(M2C_UNK, u8);                 /* extern */
M2C_UNK slot_try_change_anim_mode(M2C_UNK, u8);                 /* extern */
extern M2C_UNK scenario_session;

s32 scenario_restore_slot2(void) {
    if (((s32) M2C_FIELD(&scenario_session, u16 *, 0x68) >= 0x54) || (slot_prepare_and_show(2, M2C_FIELD(&scenario_session, u16 *, 0x68), 0x100) != 0)) {
        slot_try_change_anim_mode(3, M2C_FIELD(&scenario_session, u8 *, 0x11F));
        slot_set_speech_mode(3, M2C_FIELD(&scenario_session, u8 *, 0x12F));
        slot_set_target_anim_mode(3, M2C_FIELD(&scenario_session, u8 *, 0x11F));
        return 1;
    }
    return 0;
}
