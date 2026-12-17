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

s16 board_tile_pixel_x(s32);                             /* extern */
s16 board_tile_pixel_y(s32);                             /* extern */

void board_get_tile_pixel_position(s32 arg0, s16 *arg1, s16 *arg2) {
    s32 temp_17;

    temp_17 = arg0 & 0xFF;
    *arg1 = board_tile_pixel_x(temp_17);
    *arg2 = board_tile_pixel_y(temp_17);
}
