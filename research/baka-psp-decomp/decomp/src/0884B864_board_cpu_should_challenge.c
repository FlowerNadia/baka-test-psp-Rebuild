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

s32 exam_get_subject_rating(u8, u8);                          /* extern */
s32 board_tile_owner(s32);                    /* extern */
void *board_get_turn_info(void);                              /* extern */
s32 board_cpu_matchup_modifier(u8, u8);                          /* extern */
s32 board_cpu_score_property(void *, s32, M2C_UNK);            /* extern */
void *items_get_or_default(M2C_UNK *, s32);                /* extern */
s32 board_players_level_rank(M2C_UNK *, s32, M2C_UNK);         /* extern */
extern M2C_UNK board_player_table;

s32 board_cpu_should_challenge(s32 arg0, s32 arg1) {
    s32 temp_17;
    s32 temp_18;
    s32 temp_18_2;
    s32 temp_19_2;
    s32 temp_20;
    s32 temp_21;
    s32 temp_23;
    s32 var_22;
    s32 var_4;
    s32 result;
    u16 temp_19;
    u8 temp_16;
    u8 temp_30;
    u8 temp_30_2; u8 age;

    temp_23 = arg0 & 0xFF;
    temp_18 = arg1 & 0xFF;
    var_22 = 0x5DC;
    if (M2C_FIELD(items_get_or_default(&board_player_table, temp_23), u8 *, 0xC) != 9) {
        temp_20 = board_tile_owner(temp_18);
        temp_19 = M2C_FIELD(items_get_or_default(&board_player_table, temp_23), u16 *, 0xA);
        temp_19_2 = temp_19 - M2C_FIELD(items_get_or_default(&board_player_table, temp_20), u16 *, 0xA);
        if (temp_19_2 >= -0xBB7) {
            temp_18_2 = board_cpu_score_property(items_get_or_default(&board_player_table, temp_23), temp_18, 2) * 0x64;
            temp_16 = M2C_FIELD(items_get_or_default(&board_player_table, temp_23), u8 *, 9);
            temp_17 = board_cpu_matchup_modifier(temp_16, M2C_FIELD(items_get_or_default(&board_player_table, temp_20), u8 *, 9));
            temp_30 = M2C_FIELD(board_get_turn_info(), u8 *, 5);
            age=M2C_FIELD(board_get_turn_info(), u8 *, 3); result=1;
            if ((temp_30-age) < 6) {

                if (board_players_level_rank(&board_player_table, temp_23, 1) > 0) {
                    var_22 = -0x1F4;
                    goto block_9;
                }
            } else {
                temp_30_2 = M2C_FIELD(items_get_or_default(&board_player_table, temp_23), u8 *, 9);
                if (exam_get_subject_rating(temp_30_2, M2C_FIELD(board_get_turn_info(), u8 *, 6)) >= 0x50) {
                    var_22 = 0;
                }
                temp_21 = board_players_level_rank(&board_player_table, temp_23, 1);

                if (temp_21 < board_players_level_rank(&board_player_table, temp_20, 1)) {
                    var_22 += 0x5DC;
block_9:

                }
            }
            if ((temp_18_2 + temp_19_2 + temp_17) >= var_22) {
                return result;
            }
            /* Duplicate return node #12. Try simplifying control flow for better match */
            return 0;
        }
    }
    return 0;
}
