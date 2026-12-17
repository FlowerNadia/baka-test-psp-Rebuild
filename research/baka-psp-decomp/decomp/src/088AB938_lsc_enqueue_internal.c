typedef struct {
    s32 id;
    const u8 *name;
    u32 sum;
    void *a;
    s32 b, c, d, e;
} Entry;

typedef struct {
    u8 p0;
    s8 state;
    u8 pad[0x1a];
    s32 index, unused, count;
    u8 pad2[0x10];
    Entry q[16];
} Queue;

extern u32 libc_cstring_length(const u8 *);
extern void lsc_report_error(const char *, ...);
extern char D_0894B81C[], D_0894B848[];

static inline s32 mod16(s32 x) {
    s32 q = x + ((u32)(x >> 31) >> 28);
    q = __builtin_allegrex_ins(q, 0, 0, 4);
    return x - q;
}

s32 lsc_enqueue_internal(Queue *p, const u8 *name, void *a, s32 b, s32 c) {
    Entry *e;
    s32 id, prev, index;
    u32 i, n;
    if (!p) {
        lsc_report_error(D_0894B848);
        return -1;
    }
    if (p->count >= 16) {
        return -1;
    }
    if (!name) {
        lsc_report_error(D_0894B81C, name);
        return -1;
    }
    index = p->index;
    prev = ((Queue *)((u32)p + (mod16(index + 15) << 5)))->q[0].id;
    id = prev == 0x7fffffff ? 0 : prev + 1;
    ((Queue *)((u32)p + (index << 5)))->q[0].id = id;
    e = &((Queue *)((u32)p + (index << 5)))->q[0];
    ((Queue *)((u32)p + (index << 5)))->q[0].name = name;
    n = libc_cstring_length(name);
    ((Queue *)((u32)p + (index << 5)))->q[0].sum = 0;
    for (i = 0; i < n; i++) {
        e->sum += name[i];
    }
    e->b = b;
    e->c = c;
    e->e = 0;
    e->d = 0;
    e->a = a;
    {
        s32 next = mod16(p->index + 1);
        p->count++;
        p->index = next;
    }
    if (p->state == 1) {
        p->state = 2;
    }
    return id;
}
