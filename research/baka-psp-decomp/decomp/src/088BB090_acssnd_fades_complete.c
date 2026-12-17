extern s32 acsfdr_get_state(s32);

typedef struct {
    s32 a;
    s32 b;
    s32 handle;
} Chan;

typedef struct {
    s32 pad0[6];
    Chan channels[6];
    u8 pad60[0xC];
    s32 flag;
    u8 pad70[0x38];
    s32 count;
} SoundState;

s32 acssnd_fades_complete(SoundState *p) {
    s32 i;
    s32 r = 0;
    if (p->flag != 1) {
        for (i = 0; i < p->count; i++) {
            if (acsfdr_get_state(p->channels[i].handle) != 0) {
                break;
            }
        }
        {
            s32 d = i ^ p->count;
            if (d < 0) {
                s32 a = d | 1;
                r = a & 1;
            } else {
                s32 b = d & 1;
                r = b | 1;
            }
            if (d != 0) {
                r = 0;
            }
        }
    }
    return r;
}
