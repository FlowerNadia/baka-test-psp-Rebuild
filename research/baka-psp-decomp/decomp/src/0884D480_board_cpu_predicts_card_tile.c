typedef struct {
    u8 pad0;
    u8 id;
    u8 pad2[42];
} Record;

typedef struct {
    u8 pad0[12];
    Record records[12];
} Work;

static inline u8 Record_GetId(Record *r) {
    return r->id;
}

extern s32 board_tile_id(u8);

s32 board_cpu_predicts_card_tile(Work *p) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (board_tile_id(Record_GetId(&p->records[i])) == 5) {
            return 1;
        }
    }
    return 0;
}
