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

s32 board_tile_kind(u8);                              /* extern */
s32 board_collect_entity_neighbors(void *);                          /* extern */
void *items_get_or_default(M2C_UNK *, s32);                /* extern */
extern M2C_UNK board_scene_state;
extern M2C_UNK board_player_table;

s32 board_should_warp(s32 arg0) {
    s32 temp_17;

    temp_17 = arg0 & 0xFF;
    if ((board_tile_kind(M2C_FIELD(items_get_or_default(&board_player_table, temp_17), u8 *, 5)) == 2) && (((s32) M2C_FIELD(&board_scene_state, u8 *, 0x23) >= (s32) M2C_FIELD(&board_scene_state, u8 *, 0x24)) || (board_collect_entity_neighbors(items_get_or_default(&board_player_table, temp_17)) == 0))) {
        return 1;
    }
    return 0;
}
