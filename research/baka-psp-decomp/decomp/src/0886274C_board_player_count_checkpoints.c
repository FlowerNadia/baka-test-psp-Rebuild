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
s32 board_player_get_checkpoint(s32, s32);                        /* extern */

s32 board_player_count_checkpoints(s32 arg0) {
    s32 var_17;
    s32 var_18;

    var_18 = 0;
    var_17 = 0;
loop_1:
    if (var_17 < board_checkpoint_count()) {
        var_18 = (var_18 + board_player_get_checkpoint(arg0, var_17 & 0xFF)) & 0xFF;
        var_17 += 1;
        goto loop_1;
    }
    return var_18;
}
