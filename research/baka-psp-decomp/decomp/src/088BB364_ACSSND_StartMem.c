extern void acs_report_error(char *);
extern void ACSSND_Start(void *, void *);
extern char D_0894CF48[];

static inline void start(s32 *p, s32 *q, s32 a, s32 b) {
    q[0] = 4;
    p[16] = a;
    p[17] = b;
    ACSSND_Start(p, q);
}

void ACSSND_StartMem(s32 *p, s32 a, s32 b) {
    if (!p[22]) {
        acs_report_error(D_0894CF48);
    } else {
        start(p, p + 12, a, b);
    }
}
