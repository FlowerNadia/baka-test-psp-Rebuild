typedef struct {
    u8 *cur, *first, *last;
    u8 **node;
} DequeIter;

extern void byte_deque_find_unrolled(void *, DequeIter *, DequeIter *, s32, u8 *);

static inline DequeIter *copy_iter(DequeIter *d, const DequeIter *s) {
    d->cur = s->cur;
    d->first = s->first;
    d->last = s->last;
    d->node = s->node;
    return d;
}

static inline u8 *init_tag(u8 *t) {
    *t = 0;
    return t;
}

void byte_deque_find(void *p, DequeIter *a, DequeIter *b, s32 d) {
    struct {
        s32 pad[2];
        DequeIter x;
        DequeIter y;
        u8 flag;
    } v;
    byte_deque_find_unrolled(p, copy_iter(&v.x, a), copy_iter(&v.y, b), d, init_tag(&v.flag));
}
