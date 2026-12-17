typedef struct {
    s8 a;
    s8 b;
    u16 serial;
    s32 c;
    s32 d;
    s32 e;
} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad[28];
    s32 f30;
} Obj47;

extern Rec D_08B23970[];
extern u16 D_08B23A70[];
extern s32 D_08B23A90;
extern char D_0894E238[];

extern Obj47 *adxf_create_handle(void);
extern s32 adxstmf_open_range_sync(s32, s32, s32, s32, s64);
extern s32 adxstmf_get_state(s32);
extern s32 adxf_get_size_sectors_internal(Obj47 *);
extern void adxstmf_close_sync(s32);
extern void adxf_close_internal(Obj47 *);
extern void adx_report_error(char *);
extern void adxf_enter(void);
extern void adxf_leave(void);

static inline void log_event(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 v = D_08B23A90;
    s32 q = v + ((u32)(v >> 31) >> 28);
    s32 n;
    Rec *p;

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

Obj47 *adxf_open_path_sync(s32 arg0, s32 arg1) {
    Obj47 *o = NULL;
    adxf_enter();
    if (arg0 != 0) {
        log_event(1, 0, arg0, arg1, -1);
        o = adxf_create_handle();
        if (o != NULL) {
            o->f30 = arg1;
            o->f10 = 0;
            o->fC = 0xFFFFF;
            adxstmf_open_range_sync(o->f4, arg0, arg1, 0, 0x7FFFF800LL);
            if (adxstmf_get_state(o->f4) != 4) {
                if (o->fC == 0xFFFFF) {
                    o->fC = adxf_get_size_sectors_internal(o);
                }
            } else {
                adxstmf_close_sync(o->f4);
                adxf_close_internal(o);
                o = NULL;
            }
        }
        log_event(1, 1, arg0, arg1, -1);
    } else {
        adx_report_error(D_0894E238);
    }
    adxf_leave();
    return o;
}
