typedef struct {
    u8 pad0;
    u8 id;
    u8 pad2[42];
} Record;

typedef struct {
    u8 pad0;
    u8 index;
    u8 pad2[5];
    u8 count;
    s32 value;
    Record records[12];
} Work;

static inline u8 Record_GetId(Record *r) {
    return r->id;
}

extern s32 board_cpu_score_landing(void *, u8);
extern void *items_get_or_default(void *, u8);
extern u8 board_player_table[];

s32 board_cpu_mean_predicted_score(Work *p) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < p->count; i++) {
        sum += board_cpu_score_landing(items_get_or_default(board_player_table, p->index), Record_GetId(&p->records[i]));
    }
    switch (p->count) {
    case 0:
        return 0;
    default:
        return sum / p->count;
    }
}
