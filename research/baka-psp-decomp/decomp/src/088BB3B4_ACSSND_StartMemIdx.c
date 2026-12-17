extern void acs_report_error(char *);
extern void ACSSND_Start(void *, void *);
extern char D_0894CF78[];

static inline void start(s32 *p, s32 *q, s32 a, s32 b) {
    q[0] = 5;
    p[18] = a;
    p[19] = b;
    ACSSND_Start(p, q);
}

void ACSSND_StartMemIdx(s32 *p, s32 a, s32 b) {
    if (!p[22]) {
        acs_report_error(D_0894CF78);
    } else {
        start(p, p + 12, a, b);
    }
}
