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

extern M2C_UNK board_map_data;

void board_get_grid_bounds(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    *arg0 = M2C_FIELD(&board_map_data, u8 *, 4);
    *arg1 = M2C_FIELD(&board_map_data, u8 *, 5);
    *arg2 = M2C_FIELD(&board_map_data, u8 *, 6);
    *arg3 = M2C_FIELD(&board_map_data, u8 *, 7);
}
