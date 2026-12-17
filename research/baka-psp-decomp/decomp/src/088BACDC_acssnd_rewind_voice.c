extern void acssnd_lock(void), acssnd_unlock(void);
#define F(p, o) (*(s32 *)((char *)(p) + (o)))
typedef struct {
    s32 cur, prev, index, old;
    struct {
        s32 value, pad[2];
    } rec[1];
} Ring;

void acssnd_rewind_voice(void *p) {
    Ring *q;
    acssnd_lock();
    q = (Ring *)((char *)p + 8);
    F(p, 0x10)--;
    if (F(p, 0x10) < 0) {
        F(p, 0x10) = F(p, 0xA8) - 1;
    }
    F(p, 0x14) = F(p, 0x10) - 1;
    if (F(p, 0x14) < 0) {
        F(p, 0x14) = F(p, 0xA8) - 1;
    }
    F(p, 0xC) = q->rec[F(p, 0x14)].value;
    F(p, 0x8) = q->rec[F(p, 0x10)].value;
    acssnd_unlock();
}