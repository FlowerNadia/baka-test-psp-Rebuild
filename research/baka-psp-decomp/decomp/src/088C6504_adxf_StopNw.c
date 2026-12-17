typedef struct {
    s8 a;
    s8 b;
    u16 serial;
    s32 c;
    s32 d;
    s32 e;
} Rec;

typedef struct {
    s8 a;
    s8 state;
    s8 b;
    s8 stop;
    void *stm;
    s32 c;
    s32 d;
    s32 value;
} Adxf;

extern Rec D_08B23970[];
extern u16 D_08B23A70[];
extern s32 D_08B23A90;
extern char D_0894E600[];
extern char D_0894E628[];
extern void adxstmf_stop_async(void *);
extern void adx_report_error(char *);

static inline void log_event(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 v = D_08B23A90;
    s32 q = v + ((u32)(v >> 31) >> 28);
    s32 n;
    Rec *p;

    q = __builtin_allegrex_ins(q, 0, 0, 4);
    n = v - q;
    p = &D_08B23970[n];
    D_08B23A90 = n;
    if (b == 0) {
        D_08B23A70[a]++;
    }
    p->a = a;
    p->b = b;
    p->serial = D_08B23A70[a];
    p->c = c;
    p->d = d;
    p->e = e;
    D_08B23A90++;
}

s32 adxf_StopNw(Adxf *p) {
    log_event(7, 0, (s32)p, -1, -1);
    if (!p) {
        adx_report_error(D_0894E600);
        return -3;
    }
    if (p->state == 1) {
        return p->value;
    }
    if (p->state == 3) {
        p->state = 1;
        return p->value;
    }
    if (!p->stm) {
        adx_report_error(D_0894E628);
        return -1;
    }
    adxstmf_stop_async(p->stm);
    p->stop = 1;
    log_event(7, 1, (s32)p, -1, -1);
    return p->value;
}
