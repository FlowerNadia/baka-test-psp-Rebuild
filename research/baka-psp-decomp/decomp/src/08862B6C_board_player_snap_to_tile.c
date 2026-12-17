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

s32 board_tile_pixel_x(u8);                              /* extern */
s32 board_tile_pixel_y(u8, f32);                         /* extern */

void board_player_snap_to_tile(void *arg0) {
    f32 temp_f12;

    M2C_FIELD(arg0, s8 *, 0x1D) = 0;
    temp_f12 = (f32) board_tile_pixel_x(M2C_FIELD(arg0, u8 *, 5));
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f12;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) ((f32) board_tile_pixel_y(M2C_FIELD(arg0, u8 *, 5), temp_f12) + -100.0f);
}
