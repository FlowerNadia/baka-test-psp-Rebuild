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

s32 board_checkpoint_count();                                /* extern */
s32 board_tile_id(u8);                              /* extern */
s32 board_player_count_checkpoints(void *);                          /* extern */

s32 board_player_has_completed_lap(void *arg0) {
    s32 temp_16;

    if (board_tile_id(M2C_FIELD(arg0, u8 *, 5)) == 0) {
        temp_16 = board_player_count_checkpoints(arg0);
        if (temp_16 == board_checkpoint_count()) {
            return 1;
        }
    }
    return 0;
}
