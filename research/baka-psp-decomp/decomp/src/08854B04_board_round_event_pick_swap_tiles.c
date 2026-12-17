typedef struct DeqIter {
    u8 *cur;
    u8 *first;
    u8 *last;
    u8 **node;
} DeqIter;

typedef struct DeqRange {
    DeqIter start;
    DeqIter finish;
} DeqRange;

typedef struct ByteDeque {
    DeqRange items;
    void *map;
    s32 size;
} ByteDeque;

typedef struct DestroyScratch {
    DeqRange r2;
    DeqIter a;
    DeqIter b;
    DeqRange r3;
    u8 flag;
} DestroyScratch;

extern struct {
    s32 (*fn[27])();
} D_0893C00C;

extern char D_0893D780[];

extern s32 board_tile_count(void);
extern u8 board_tile_owner(u8);
extern void libc_puts(char *);
extern void libc_abort(void);
extern void deque_byte_iter_offset(ByteDeque *, DeqIter *, s32);
extern void byte_deque_destroy(ByteDeque *, s32);
extern void byte_deque_init_map(ByteDeque *, s32);
extern void byte_deque_push_back_grow(ByteDeque *, u8 *);
extern void byte_deque_shuffle(DeqIter *, DeqIter *, void *);
extern void byte_deque_find(DeqIter *, DeqIter *, DeqIter *, u8 *);

static inline void copy_iter(DeqIter *d, DeqIter *s) {
    u32 *src = (u32 *)s;
    d->cur = (u8 *)src[0];
    d->first = (u8 *)src[1];
    d->last = (u8 *)src[2];
    d->node = (u8 **)src[3];
}

#define INIT_DEQUE(q, qp) \
    do { \
        (q).items.start.cur = 0; \
        (q).items.start.first = 0; \
        (q).items.start.last = 0; \
        (q).items.start.node = 0; \
        (q).items.finish.cur = 0; \
        (q).items.finish.first = 0; \
        (q).items.finish.last = 0; \
        (q).items.finish.node = 0; \
        (qp) = &(q); \
        (q).map = 0; \
        (q).size = 0; \
        byte_deque_init_map((qp), 0); \
    } while (0)

#define COPY_RANGE(d1, d2, q) \
    do { \
        (d1).cur = (q).items.start.cur; \
        (d1).first = (q).items.start.first; \
        (d1).last = (q).items.start.last; \
        (d1).node = (q).items.start.node; \
        (d2).cur = (q).items.finish.cur; \
        (d2).first = (q).items.finish.first; \
        (d2).last = (q).items.finish.last; \
        (d2).node = (q).items.finish.node; \
    } while (0)

#define DESTROY_DEQUE(q, qp, ds) \
    do { \
        DeqIter *r2p; \
        (ds).r2.start.cur = (q).items.start.cur; \
        (ds).r2.start.first = (q).items.start.first; \
        (ds).r2.start.last = (q).items.start.last; \
        (ds).r2.start.node = (q).items.start.node; \
        r2p = &(ds).r2.start; \
        (ds).r2.finish.cur = (q).items.finish.cur; \
        (ds).r2.finish.first = (q).items.finish.first; \
        (ds).r2.finish.last = (q).items.finish.last; \
        (ds).r2.finish.node = (q).items.finish.node; \
        copy_iter(&(ds).a, r2p); \
        copy_iter(&(ds).b, &(ds).r2.finish); \
        copy_iter(&(ds).r3.start, &(ds).a); \
        copy_iter(&(ds).r3.finish, &(ds).b); \
        (ds).flag = 0; \
        byte_deque_destroy((qp), 0); \
    } while (0)

#define DEQUE_SIZE(q) \
    ((u32)(((q).items.finish.node - (q).items.start.node) * 128 + \
           ((q).items.finish.cur - (q).items.finish.first) + \
           ((q).items.start.last - (q).items.start.cur) - 128))

#define PUSH_BACK(q, qp, v, vp) \
    do { \
        u8 *last = (q).items.finish.last; \
        u8 *cur = (q).items.finish.cur; \
        if (cur != last - 1) { \
            u8 *dst = cur; \
            if (dst) { \
                *dst = (v); \
                cur = (q).items.finish.cur; \
            } \
            (q).items.finish.cur = cur + 1; \
        } else { \
            byte_deque_push_back_grow((qp), (vp)); \
        } \
    } while (0)

static inline u8 ptr_eq(u8 *a, u8 *b) {
    return a == b;
}

u8 board_round_event_pick_swap_tiles(u8 *arg0) {
    struct {
        u32 pad;
        DeqIter a;
        DeqIter b;
    } shuf;
    u8 val;
    ByteDeque q1;
    ByteDeque q2;
    ByteDeque q3;
    DeqIter find_res;
    DeqIter find_a;
    DeqIter find_b;
    DeqIter find_end;
    struct {
        u8 tmp1;
        u8 tmp2;
        u8 pad[6];
    } tmps;
    DeqIter at0;
    DeqIter at1;
    DeqIter at2;
    DeqIter at3;
    DestroyScratch ds1;
    DestroyScratch ds2;
    DestroyScratch ds3;
    DestroyScratch ds4;
    DestroyScratch ds5;
    DestroyScratch ds6;

    s32 i1, i2;
    u8 *self;
    ByteDeque *dq1;
    ByteDeque *dq2;
    ByteDeque *dq3;
    DeqIter *p_res;
    DeqIter *p_a;
    DeqIter *p_b;
    u8 *p_val;
    u8 *p_t1;
    u8 *p_t2;
    DeqIter *p_shuf_a;
    DeqIter *p_shuf_b;
    void *p_rng;

    i1 = 1;
    self = (u8 *)1;
    p_res = (DeqIter *)1;
    p_a = (DeqIter *)1;
    dq1 = (ByteDeque *)1;
    dq3 = (ByteDeque *)1;
    dq2 = (ByteDeque *)1;
    p_b = (DeqIter *)1;
    p_val = (u8 *)1;

    self = arg0;
    val = 0;
    INIT_DEQUE(q1, dq1);
    INIT_DEQUE(q2, dq2);
    INIT_DEQUE(q3, dq3);

    i1 = 0;
    p_res = &find_res;
    p_a = &find_a;
    p_b = &find_b;
    p_val = &val;

    for (; i1 < board_tile_count(); i1++) {
        val = board_tile_owner((u8)i1);
        if (val < 4) {
            u8 *start = 0;
            u8 *cur = q1.items.finish.cur;
            u8 *last = q1.items.finish.last;
            start = q1.items.start.cur;
            if (!ptr_eq(cur, start)) {
                u8 *res_cur;
                u8 **node;
                find_a.cur = start;
                find_a.first = q1.items.start.first;
                find_a.last = q1.items.start.last;
                find_a.node = q1.items.start.node;
                find_b.cur = cur;
                find_b.first = q1.items.finish.first;
                find_b.last = last;
                find_b.node = q1.items.finish.node;
                byte_deque_find(p_res, p_a, p_b, p_val);
                cur = q1.items.finish.cur;
                find_end.cur = cur;
                find_end.first = q1.items.finish.first;
                find_end.last = q1.items.finish.last;
                node = q1.items.finish.node;
                last = find_end.last;
                res_cur = find_res.cur;
                find_end.node = node;
                if (!ptr_eq(res_cur, find_end.cur)) {
                    continue;
                }
            }
            if (cur != last - 1) {
                u8 *dst = cur;
                if (dst) {
                    *dst = val;
                    cur = q1.items.finish.cur;
                }
                q1.items.finish.cur = cur + 1;
            } else {
                byte_deque_push_back_grow(dq1, p_val);
            }
        }
    }

    if (DEQUE_SIZE(q1) < 2) {
        DESTROY_DEQUE(q3, dq3, ds1);
        DESTROY_DEQUE(q2, dq2, ds2);
        DESTROY_DEQUE(q1, dq1, ds3);
        return 0;
    }

    i2 = 1;
    p_t2 = (u8 *)1;
    p_t1 = (u8 *)1;
    p_rng = (void *)1;
    p_shuf_b = (DeqIter *)1;

    D_0893C00C.fn[5](D_0893C00C.fn[20]());
    shuf.a.cur = q1.items.start.cur;
    shuf.a.first = q1.items.start.first;
    shuf.a.last = q1.items.start.last;
    shuf.a.node = q1.items.start.node;
    p_shuf_a = &shuf.a;
    shuf.b.cur = q1.items.finish.cur;
    shuf.b.first = q1.items.finish.first;
    shuf.b.last = q1.items.finish.last;
    shuf.b.node = q1.items.finish.node;
    p_shuf_b = &shuf.b;
    p_rng = &D_0893C00C.fn[6];
    byte_deque_shuffle(p_shuf_a, p_shuf_b, p_rng);

    if (DEQUE_SIZE(q1) == 0) {
        libc_puts(D_0893D780);
        libc_abort();
        for (;;) {
        }
    }
    deque_byte_iter_offset(dq1, &at0, 0);
    {
        s32 dn = q1.items.finish.node - q1.items.start.node;
        self[2] = *at0.cur;
        if ((u32)(dn * 128 + (q1.items.finish.cur - q1.items.finish.first) +
                  (q1.items.start.last - q1.items.start.cur) - 128) < 2) {
            libc_puts(D_0893D780);
            libc_abort();
            for (;;) {
            }
        }
    }
    deque_byte_iter_offset(dq1, &at1, 1);
    self[3] = *at1.cur;

    i2 = 0;
    p_t1 = &tmps.tmp1;
    p_t2 = &tmps.tmp2;
    for (; i2 < board_tile_count(); i2++) {
        u8 v;
        val = board_tile_owner((u8)i2);
        v = val;
        if (v == self[2]) {
            tmps.tmp1 = i2;
            PUSH_BACK(q2, dq2, tmps.tmp1, p_t1);
        } else if (v == self[3]) {
            tmps.tmp2 = i2;
            PUSH_BACK(q3, dq3, tmps.tmp2, p_t2);
        }
    }

    COPY_RANGE(shuf.b, shuf.a, q2);
    i2 = (s32)&shuf.a;
    byte_deque_shuffle(p_shuf_b, (DeqIter *)i2, p_rng);

    COPY_RANGE(shuf.b, shuf.a, q3);
    byte_deque_shuffle(p_shuf_b, (DeqIter *)i2, p_rng);

    if (DEQUE_SIZE(q2) == 0) {
        libc_puts(D_0893D780);
        libc_abort();
        for (;;) {
        }
    }
    deque_byte_iter_offset(dq2, &at2, 0);
    {
        s32 dn = q3.items.finish.node - q3.items.start.node;
        self[4] = *at2.cur;
        if ((u32)(dn * 128 + (q3.items.finish.cur - q3.items.finish.first) +
                  (q3.items.start.last - q3.items.start.cur) - 128) == 0) {
            libc_puts(D_0893D780);
            libc_abort();
            for (;;) {
            }
        }
    }
    deque_byte_iter_offset(dq3, &at3, 0);
    {
        u8 *v = at3.cur;
        u8 *c0 = q3.items.start.cur;
        u8 *f0 = q3.items.start.first;
        DeqIter *r2p, *r2f;
        self[5] = *v;
        ds4.r2.start.cur = c0;
        ds4.r2.start.first = f0;
        r2f = &ds4.r2.finish;
        ds4.r2.start.last = ((DeqIter *)&q3)->last;
        ds4.r2.start.node = q3.items.start.node;
        r2p = &ds4.r2.start;
        ds4.r2.finish.cur = q3.items.finish.cur;
        ds4.r2.finish.first = q3.items.finish.first;
        ds4.r2.finish.last = q3.items.finish.last;
        ds4.r2.finish.node = q3.items.finish.node;
        copy_iter(&ds4.a, r2p);
        copy_iter(&ds4.b, r2f);
        copy_iter(&ds4.r3.start, &ds4.a);
        copy_iter(&ds4.r3.finish, &ds4.b);
        ds4.flag = 0;
        byte_deque_destroy(dq3, 0);
    }
    DESTROY_DEQUE(q2, dq2, ds5);
    DESTROY_DEQUE(q1, dq1, ds6);
    return 1;
}
