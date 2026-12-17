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

void *board_get_group_record(s32, s32);                      /* extern */

u8 board_group_tile_at(s32 arg0, s32 arg1) {
    s32 temp_16;
    s32 temp_4;
    s32 temp_5;

    temp_16 = arg1 & 0xFF;
    temp_5 = temp_16 < 8;
    temp_4 = arg0 & 0xFF;
    if (temp_5 == 0) {
        return M2C_FIELD(board_get_group_record(temp_4, temp_5), u8 *, 4);
    }
    return M2C_FIELD(((u8 *)board_get_group_record(temp_4, temp_5) + temp_16), u8 *, 4);
}
