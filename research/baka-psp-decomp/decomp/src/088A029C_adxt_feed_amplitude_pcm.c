typedef struct Stream Stream;
typedef struct Chunk { void *data; s32 size; u32 x, y; } Chunk;
typedef struct Methods {
    void *pad[6];
    void (*acquire)(Stream *, s32, s32, Chunk *);
    void (*release)(Stream *, s32, Chunk *);
    void (*commit)(Stream *, s32, Chunk *);
    s32 (*ready)(Stream *, s32);
} Methods;
struct Stream { Methods *vt; };
typedef struct Adx {
    u8 pad[0x74];
    void *work;
    Stream *small[2];
    Stream *large[2];
} Adx;

extern void adx_lock_type_1(void), adx_unlock_type_1(void);
extern void libc_copy_bytes(void *, void *, s32);
extern void adxt_peak_service(void *);
extern void adxt_query_time(Adx *, s32 *, s32 *);

void adxt_feed_amplitude_pcm(Adx *p, s32 ch, u8 *src, s32 len) {
    Stream **small;
    Stream *a, *b;
    Chunk c;
    s32 lo, hi, i;

    adx_lock_type_1();
    small = p->small;
    a = small[ch];
    b = p->large[ch];

    for (i = 0; i < 2; i++) {
        a->vt->acquire(a, 0, len, &c);
        libc_copy_bytes(c.data, src, c.size);
        a->vt->commit(a, 1, &c);
        src += c.size;
        len -= c.size;
    }

    adxt_peak_service(p->work);
    adxt_query_time(p, &lo, &hi);

    while (1) {
        b->vt->acquire(b, 1, 16, &c);
        if (c.size == 0) {
            break;
        }
        if (((s32 *)c.data)[1] >= lo) {
            b->vt->release(b, 1, &c);
            break;
        }
        if (!b->vt->ready(b, 1)) {
            b->vt->release(b, 1, &c);
            break;
        }
        b->vt->commit(b, 0, &c);
    }
    adx_unlock_type_1();
}
