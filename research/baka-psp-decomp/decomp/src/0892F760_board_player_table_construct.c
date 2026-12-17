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

M2C_UNK board_player_reset(s32);                         /* extern */
M2C_UNK board_players_clear_count(s32);                         /* extern */
M2C_UNK runtime_construct_array_without_cleanup(s32, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
extern M2C_UNK board_player_construct;

s32 board_player_table_construct(s32 arg0) {
    runtime_construct_array_without_cleanup(arg0 + 4, 4, 0x28, &board_player_construct);
    board_player_reset(arg0 + 0xA4);
    board_players_clear_count(arg0);
    return arg0;
}
