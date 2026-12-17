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

M2C_UNK scenario_reset_session(M2C_UNK);                     /* extern */
M2C_UNK save_playtime_rebase();                            /* extern */
s32 save_checksum_mismatch(s32, M2C_UNK);                    /* extern */
M2C_UNK libc_copy_bytes(M2C_UNK *, s32, M2C_UNK);     /* extern */
extern M2C_UNK scenario_session;
extern M2C_UNK savedata_work;

s32 save_restore_first_slot_if_requested(s32 arg0) {
    s32 var_17;

    var_17 = 0;
    if (arg0 != 0) {
        var_17 = save_checksum_mismatch(M2C_FIELD(&savedata_work, s32 *, 8) + 0x2000, 0x4E) & 0xFF;
        if (var_17 == 0) {
            scenario_reset_session(0);
            libc_copy_bytes(&scenario_session, M2C_FIELD(&savedata_work, s32 *, 8) + 0x4000, 0xDFC);
            save_playtime_rebase();
        }
    }
    return var_17;
}
