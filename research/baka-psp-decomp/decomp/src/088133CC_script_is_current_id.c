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

s32 script_valid_stat_index(s32);                             /* extern */
extern M2C_UNK scenario_session;

s32 script_is_current_id(s32 arg0) {
    s32 temp_16;

    temp_16 = arg0 & 0xFFFF & 0xFFF & 0xFF;
    if ((script_valid_stat_index(temp_16) != 0) && (M2C_FIELD(&scenario_session, u8 *, 0x12) == temp_16)) {
        return 1;
    }
    return 0;
}
