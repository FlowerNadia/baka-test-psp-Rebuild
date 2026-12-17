typedef struct {
    s8 a;
    s8 b;
    u16 serial;
    s32 c;
    s32 d;
    s32 e;
} Rec;

typedef struct {
    u8 p0[4];
    s32 handle;
    u8 p8[4];
    s32 size;
    s32 pos;
    u8 p14[24];
    s32 mode;
    s32 other;
} File;

extern Rec D_08B23970[];
extern u16 D_08B23A70[];
extern s32 D_08B23A90;
extern void adxf_enter(void);
extern void adxf_leave(void);
extern File *adxf_create_handle(void);
extern void adxstmf_open_range_sync(s32, s32, s32, s32, s64);
extern s32 adxstmf_get_state(s32);
extern void adxstmf_close_sync(s32);
extern void adxf_close_internal(File *);

static inline s32 align16(s64 q) {
    s32 x = (s32)q;
    x = (x & ~15U);
    return x;
}

static inline void log_event_start(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 v = D_08B23A90;
    s32 q = align16(v + ((u32)(v >> 31) >> 28));
    s32 n;
    Rec *p;

    n = v - q;
    p = &D_08B23970[n];
    D_08B23A70[a]++;
    p->a = a;
    p->b = b;
    p->serial = D_08B23A70[a];
    p->c = c;
    p->d = d;
    p->e = e;
    D_08B23A90 = n + 1;
}

static inline void log_event_end(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 v = D_08B23A90;
    s32 q = v + ((u32)(v >> 31) >> 28);
    s32 n;
    Rec *p;

    q = (q & ~15U);
    n = v - q;
    p = &D_08B23970[n];
    p->a = a;
    p->b = b;
    p->serial = D_08B23A70[a];
    p->c = c;
    p->d = d;
    p->e = e;
    D_08B23A90 = n + 1;
}

File *adxf_open_range_sync(s32 a, s32 b, s32 c, s32 d) {
    File *f;

    adxf_enter();
    log_event_start(1, 0, a, b, -1);
    f = adxf_create_handle();
    if (f != NULL) {
        f->mode = c;
        f->other = b;
        f->pos = 0;
        f->size = d;
        adxstmf_open_range_sync(f->handle, a, b, c, (s64)d * 2048);
        if (adxstmf_get_state(f->handle) == 4) {
            adxstmf_close_sync(f->handle);
            adxf_close_internal(f);
            f = NULL;
        }
    }
    log_event_end(1, 1, a, b, -1);
    adxf_leave();
    return f;
}
