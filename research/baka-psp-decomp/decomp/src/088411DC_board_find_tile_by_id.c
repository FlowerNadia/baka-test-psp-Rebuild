typedef struct {
    u8 id;
    u8 pad[19];
} Rec20;

typedef struct {
    u8 pad[9];
    u8 count;
    u8 pad2[6];
    Rec20 items[64];
} List;

extern List board_map_data;

u8 board_find_tile_by_id(u8 key) {
    s32 i;
    for (i = 0; i < board_map_data.count; i++) {
        if (board_map_data.items[i].id == key) {
            return i;
        }
    }
    return 0xFF;
}