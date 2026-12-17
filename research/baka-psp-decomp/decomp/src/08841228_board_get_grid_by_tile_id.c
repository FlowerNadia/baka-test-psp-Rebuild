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

s32 board_find_tile_by_id(s32);                             /* extern */
s32 board_tile_column(s32);                             /* extern */
s32 board_tile_row(s32);                             /* extern */

void board_get_grid_by_tile_id(s32 arg0, s16 *arg1, s16 *arg2) {
    s32 temp_2;

    temp_2 = board_find_tile_by_id(arg0 & 0xFF);
    *arg1 = board_tile_column(temp_2) & 0xFF;
    *arg2 = board_tile_row(temp_2) & 0xFF;
}
