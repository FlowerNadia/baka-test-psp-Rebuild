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

u8 board_neighbor_at(u8, s32);                          /* extern */

void board_player_take_exit(void *arg0, s32 arg1) {
    u8 temp_4;

    temp_4 = M2C_FIELD(arg0, u8 *, 5);
    M2C_FIELD(arg0, u8 *, 6) = temp_4;
    M2C_FIELD(arg0, u8 *, 5) = board_neighbor_at(temp_4, arg1 & 0xFF);
}
