typedef struct {
    u16 ids[4];
    u8 vals[4];
    u8 pad[8];
} Group57;

typedef struct {
    u8 pad[10];
    u8 flag;
    u8 pad2[13];
    Group57 groups[1];
} Entry57;

extern u16 *text_block_lookup_string(u8, u16);

s32 text_block_max_columns(Entry57 *p, u8 group) {
    u8 best = 0;
    u8 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u16 id = p->groups[group].ids[i];
        if (id < 129) {
            u16 *str = text_block_lookup_string(p->groups[group].vals[i], id);
            while (*str != 65535) {
                if (*str == 65534) {
                    if (best < count) best = count;
                    count = 0;
                } else {
                    count++;
                }
                str++;
            }
            if (p->flag == 1) {
                if (best < count) best = count;
                count = 0;
            }
        }
    }
    if (best < count) best = count;
    return best;
}
