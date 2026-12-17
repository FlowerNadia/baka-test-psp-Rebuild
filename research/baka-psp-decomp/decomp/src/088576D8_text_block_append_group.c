typedef struct {
    u32 unk00;
    u16 ids[4];
    u8 mode[4];
    s16 x;
    s16 y;
} Entry;

typedef struct {
    u8 a, b, c, count;
    s16 e, f;
    u8 g, h, i, j, k, l, m, n;
    s16 o, p;
    Entry entries[32];
} Obj;

s32 text_block_append_group(Obj *p, u8 mode, u16 *ids, s16 x, s16 y) {
    u8 n = p->count;
    if (n >= 32) {
        return 0;
    } else {
        s32 i;
        p->entries[n].x = x;
        p->entries[n].y = y;
        for (i = 0; i < 4; i++) {
            p->entries[n].ids[i] = ids[i];
            p->entries[n].mode[i] = mode;
        }
        p->count = n + 1;
        return 1;
    }
}