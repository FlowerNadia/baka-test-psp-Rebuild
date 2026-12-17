typedef struct {
    u8 pad[0x2b];
    u8 next;
    u8 pad2[0x44 - 0x2c];
    u8 count;
    u8 pad3[0xd6 - 0x45];
    s16 active;
} State5;

typedef struct {
    u8 pad[5];
    u8 group;
} Item5;

extern State5 board_scene_state;
extern u8 board_player_table[];

s32 board_tile_count(void);
Item5 *items_get_or_default(void *, s32);
s32 board_draw_player_marker(u8, u8);
void board_draw_active_player(u8);

void board_draw_players(void) {
    s32 count, i, j;

    if (board_scene_state.active == 0) {
        u8 sum = 0;
        count = board_tile_count();
        for (i = 0; i < count; i++) {
            sum = 0;
            for (j = board_scene_state.count - 1; j >= 0; j--) {
                if (items_get_or_default(board_player_table, j)->group == i) {
                    sum += board_draw_player_marker(j, sum);
                }
            }
        }
        board_draw_active_player(board_scene_state.next);
    }
}
