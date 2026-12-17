typedef struct {
    s8 a;
    s8 b;
    u16 serial;
    s32 c;
    s32 d;
    s32 e;
} Rec;

typedef struct Obj {
    u8 pad[4];
    void *handle;
    u8 pad8[4];
    s32 mask;
    s32 state;
    u8 pad14[28];
    s32 size;
} Obj;

extern Rec D_08B23970[];
extern u16 D_08B23A70[];
extern s32 D_08B23A90;
extern char D_0894E260[];

extern void adxf_enter(void);
extern void adxf_leave(void);
extern void adx_report_error(char *);
extern Obj *adxf_create_handle(void);
extern void adxstmf_open_range_async(void *, void *, s32, s32, s64);

static inline __attribute__((always_inline)) void log_event(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 v = D_08B23A90;
    s32 q;
    s32 n;
    Rec *p;

    if (b == 0) {
        q = v + ((u32)(v >> 31) >> 28);
    } else {
        q = v + ((u32)(v >> 31) >> 28);
    }
    q &= ~15U;
    n = v - q;
    p = &D_08B23970[n];
    if (b == 0) {
        D_08B23A70[a]++;
    }
    p->a = a;
    p->b = b;
    p->serial = D_08B23A70[a];
    p->c = c;
    p->d = d;
    p->e = e;
    D_08B23A90 = n + 1;
}

Obj *adxf_open_path_async(void *p, s32 n) {
    Obj *o = NULL;

    adxf_enter();
    if (p != NULL) {
        log_event(1, 0, (s32)p, n, -1);
        o = adxf_create_handle();
        if (o != NULL) {
            o->mask = 0xFFFFF;
            o->size = n;
            o->state = 0;
            adxstmf_open_range_async(o->handle, p, n, 0, 0x7FFFF800LL);
        }
        log_event(1, 1, (s32)p, n, -1);
    } else {
        adx_report_error(D_0894E260);
    }
    adxf_leave();
    return o;
}
