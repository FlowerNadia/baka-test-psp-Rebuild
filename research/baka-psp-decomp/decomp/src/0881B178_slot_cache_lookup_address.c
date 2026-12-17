typedef struct {
    s16 kind;
    s16 id;
} Entry;

typedef struct {
    s16 count;
    s16 pad;
    u32 unk;
    Entry *entries;
    u32 unkC;
} Table;

extern Table D_089587E0[4];
extern u8 D_0896AC30[];
extern s32 slot_bank_block_address(u8, u8);

s32 slot_cache_lookup_address(u8 arg0, s16 arg1) {
    s32 i, j;
    s32 k;

    if (D_0896AC30[0x3B1] != 0) {
        k = arg0;
        if (k != 5 && arg0 >= 3 && arg0 < 7) {
            k = 3;
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_089587E0[i].count; j++) {
                if (D_089587E0[i].entries[j].kind != -2 &&
                    D_089587E0[i].entries[j].kind == k &&
                    D_089587E0[i].entries[j].id == arg1) {
                    return slot_bank_block_address(i, j);
                }
            }
        }
    }
    return 0;
}
