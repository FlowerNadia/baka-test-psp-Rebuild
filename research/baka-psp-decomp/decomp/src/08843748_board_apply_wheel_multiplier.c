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

void *items_get_or_default(M2C_UNK *, s32);                /* extern */
extern M2C_UNK board_player_table;

s32 board_apply_wheel_multiplier(s32 arg0, s32 arg1) {
    s32 temp_16;
    u8 temp_4;

    temp_16 = arg1 & 0xFF;
    temp_4 = M2C_FIELD(items_get_or_default(&board_player_table, arg0 & 0xFF), u8 *, 0xC);
    switch ((s32) temp_4) {                         /* irregular */
    case 6:
        return (temp_16 * 2) & 0xFF;
    default:
        return temp_16;
    case 7:
        return (temp_16 * 3) & 0xFF;
    }
}
