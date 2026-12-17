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

void *items_get_or_default(M2C_UNK *, u8);                 /* extern */
extern M2C_UNK board_scene_state;
extern M2C_UNK board_player_table;

s32 board_can_challenge_owner(void) {
    if (M2C_FIELD(items_get_or_default(&board_player_table, M2C_FIELD(&board_scene_state, u8 *, 0x46)), u8 *, 0xC) != 9) {
        return 1;
    }
    return 0;
}
