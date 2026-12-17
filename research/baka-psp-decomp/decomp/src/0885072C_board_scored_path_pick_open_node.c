typedef struct {
    s32 a, b, c;
    u8 mode, active;
    u8 pad[2];
} Slot;

typedef struct {
    u8 pad[0xC];
    Slot slots[64];
} Obj;

extern s32 board_tile_count(void);

s32 board_scored_path_pick_open_node(Obj *p) {
    s32 min = 100000;
    u8 best = 255;
    s32 i = 0;
    s32 n = board_tile_count();
    for (; i < n; i++) {
        if (p->slots[i].active == 1) {
            s32 v = p->slots[i].a - p->slots[i].c;
            if (v < min) {
                min = v;
                best = i;
            }
        }
    }
    return best;
}