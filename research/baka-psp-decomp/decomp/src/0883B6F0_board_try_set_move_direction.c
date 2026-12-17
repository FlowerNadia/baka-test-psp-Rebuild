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

M2C_UNK sound_play_rotating_effect(M2C_UNK);                     /* extern */
s32 board_neighbor_slot_for_direction(u8, s32);                         /* extern */
s32 board_neighbor_in_direction(u8, s32);                         /* extern */
s32 board_is_forward_neighbor(s32, u8);                         /* extern */
void *items_get_or_default(M2C_UNK *, s32);                /* extern */
extern M2C_UNK board_player_table;

void board_try_set_move_direction(s32 arg0, s32 arg1) {
    s32 temp_17;
    void *temp_2;

    temp_17 = arg1 & 0xFF;
    temp_2 = items_get_or_default(&board_player_table, arg0 & 0xFF);
    if ((board_neighbor_slot_for_direction(M2C_FIELD(temp_2, u8 *, 5), temp_17) < 4) && (board_is_forward_neighbor(board_neighbor_in_direction(M2C_FIELD(temp_2, u8 *, 5), temp_17), M2C_FIELD(temp_2, u8 *, 6)) != 0) && (M2C_FIELD(temp_2, u8 *, 7) != temp_17)) {
        sound_play_rotating_effect(2);
        M2C_FIELD(temp_2, u8 *, 7) = (u8) (temp_17 & 0xFF);
    }
}
