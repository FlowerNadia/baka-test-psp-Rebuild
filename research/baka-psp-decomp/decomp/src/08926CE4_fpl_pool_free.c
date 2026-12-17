typedef struct Block6CE4 {
    struct Block6CE4 *next;
    s32 units;
} Block6CE4;

typedef struct {
    void *magic;
    s32 unused;
    s32 size;
    s32 used;
    s32 other;
    Block6CE4 *free;
} Heap6CE4;

s32 fpl_pool_free(Heap6CE4 *heap, void *mem) {
    Block6CE4 *b = (Block6CE4 *)mem - 1;
    Block6CE4 *p, *q;
    s32 n;

    if (!heap || heap->magic != (u8 *)heap - 1)
        return -4;
    if (!mem || b->next != (Block6CE4 *)heap || (n = b->units) <= 0)
        return -1;
    if ((u32)b < (u32)((u8 *)heap + 24) || (u32)b >= (u32)((u8 *)heap + heap->size))
        return -2;
    for (p = heap->free; !((u32)p < (u32)b && (u32)b < (u32)p->next); p = p->next) {
        if (b == p)
            return -3;
        if ((u32)p >= (u32)p->next && (((u32)b < (u32)p->next) | ((u32)p < (u32)b)))
            break;
    }
    q = p->next;
    if ((u32)b < (u32)q && (u32)q < (u32)(b + n))
        return -3;
    if ((u32)p < (u32)b && (u32)b < (u32)(p + p->units))
        return -3;
    if (n >= 2) {
        u32 *d = (u32 *)(b + 1);
        d[0] = 0xDEADBEEF;
        d[1] = 0xDEADBEEF;
        if (p->units >= 3) {
            volatile u32 *end = (volatile u32 *)(b + b->units);
            end[-1] = 0xDEADBEEF;
            end[-2] = 0xDEADBEEF;
        }
    }
    heap->used -= b->units;
    if (b + b->units == q && q->units > 0) {
        b->units += q->units;
        b->next = q->next;
        q->units = 0;
        q->next = 0;
    } else {
        b->next = q;
    }
    if (b == p + p->units) {
        p->units += b->units;
        p->next = b->next;
        b->units = 0;
        b->next = 0;
    } else {
        p->next = b;
    }
    heap->free = p;
    return 0;
}
