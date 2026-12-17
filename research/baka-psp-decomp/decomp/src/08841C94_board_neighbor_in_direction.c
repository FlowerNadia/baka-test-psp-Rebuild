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

s32 board_neighbor_slot_for_direction(s32, s32);                         /* extern */
s32 board_tile_at(s32);                              /* extern */

s32 board_neighbor_in_direction(s32 arg0, s32 arg1) {
    s32 temp_16;
    s32 temp_4;
    s32 temp_17;

    temp_17 = arg0 & 0xFF;
    temp_16 = board_neighbor_slot_for_direction(temp_17, arg1 & 0xFF);
    temp_4 = board_tile_at(temp_17);
    if (temp_16 < 4) {
        u8 *entry=(u8*)temp_4; return entry[temp_16+16];
    }
    return temp_17;
}
