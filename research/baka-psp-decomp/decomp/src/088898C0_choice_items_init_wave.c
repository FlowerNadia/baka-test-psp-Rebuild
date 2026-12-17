typedef struct {
    u8 index;
    u8 count;
    u8 pos;
    u8 angle;
    u8 reverse;
    u8 extra;
    u8 z0;
    u8 z1;
    s16 value;
    s16 alpha;
} Item;

extern f32 choice_wave_amplitude;
extern s32 D_0895BA0C;

typedef struct {
    void *pad[3];
    f32 (*fn)(u8);
} Table;
extern Table D_0893C00C;

void choice_items_init_wave(Item *p, u8 count, u8 step, u8 reverse, u8 extra) {
    s32 i;

    D_0895BA0C = 6;
    for (i = 0; i < count; i++) {
        p[i].index = i;
        p[i].count = count;
        p[i].pos = (reverse == 1) ? ((count - 1 - i) * step) : (i * step);
        p[i].angle = (reverse == 1) ? 192 : 64;
        p[i].reverse = (reverse == 1);
        p[i].extra = extra;
        p[i].z0 = 0;
        p[i].z1 = 0;
        p[i].value = (s32)(choice_wave_amplitude * D_0893C00C.fn(p[i].angle) + choice_wave_amplitude);
        p[i].alpha = (reverse == 1) ? 255 : 0;
    }
}
