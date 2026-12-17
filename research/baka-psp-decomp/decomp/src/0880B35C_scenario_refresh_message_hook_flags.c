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

u8 event_hook_query(M2C_UNK, s32);                     /* extern */
extern M2C_UNK scenario_session;
extern M2C_UNK dialogue_script_state;

void scenario_refresh_message_hook_flags(s32 arg0) {
    if (arg0 & 0xFF) {
        M2C_FIELD(&dialogue_script_state, u8 *, 0xC60) = event_hook_query(2, M2C_FIELD(&scenario_session, s32 *, 4) & 0xFFFF);
        M2C_FIELD(&dialogue_script_state, u8 *, 0xC61) = (u8) M2C_FIELD(&dialogue_script_state, u8 *, 0xC60);
    }
}
