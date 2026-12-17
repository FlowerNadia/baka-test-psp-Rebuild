typedef struct {
    u16 a;
    volatile u16 b;
    u16 c;
    u8 pad[6];
    s16 d;
} Entry;

extern u8 pad_state[];

u16 pad_get_pressed(s32 n) {
    if (n <= 0) {
        Entry *p = (Entry *)(pad_state + 4 + n * 140);
        return p->b;
    }
    return 0;
}