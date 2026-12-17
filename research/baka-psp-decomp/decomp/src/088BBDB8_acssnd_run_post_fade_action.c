typedef struct Voice Voice;
typedef struct {
    void *pad[8];
    void (*fn8)(Voice *);
    void (*fn9)(Voice *, s32);
} VTable;
struct Voice {
    VTable *vt;
};
typedef struct {
    Voice *voice;
    s8 state, kind;
    u8 pad[2];
    void *stream;
} Entry;
typedef struct {
    char pad[0xb0];
    s32 start;
    char gap[8];
    s32 end;
} Obj;

extern void acssnd_lock(void);
extern void acssnd_unlock(void);
extern void acssnd_dispatch_start(Obj *, void *);
extern void acssnd_begin_fade_in(Obj *, Entry *, s32, s32);

void acssnd_run_post_fade_action(Obj *a, Entry *b) {
    switch (b->kind) {
        case 0:
        default:
            break;
        case 1: {
            s32 count;
            acssnd_lock();
            count = a->end > a->start ? a->end - a->start : 0;
            acssnd_begin_fade_in(a, b, count, 0);
            acssnd_unlock();
            acssnd_dispatch_start(a, (char *)a + 0x30);
            break;
        }
        case 2:
            b->voice->vt->fn8(b->voice);
            break;
        case 3:
            b->voice->vt->fn9(b->voice, 1);
            break;
    }
}
