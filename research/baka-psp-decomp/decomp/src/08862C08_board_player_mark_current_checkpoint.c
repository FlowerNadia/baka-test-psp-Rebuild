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

s32 board_tile_id(u8);                              /* extern */
M2C_UNK board_player_set_checkpoint(void *, s32, M2C_UNK);        /* extern */
s32 board_player_is_on_checkpoint();                                /* extern */

void board_player_mark_current_checkpoint(void *arg0) {
    if (board_player_is_on_checkpoint() != 0) {
        board_player_set_checkpoint(arg0, (board_tile_id(M2C_FIELD(arg0, u8 *, 5)) - 1) & 0xFF, 1);
    }
}
