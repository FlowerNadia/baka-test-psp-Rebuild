typedef struct {s8 used;volatile u8 active;u8 flag,mode;void *stream;u32 a;u8 pad[8];u32 b,c,d;u8 pad2[8];u32 size;u8 pad3[8];} AdxHandle;
extern AdxHandle D_08B23230[16];
extern char D_0894E044[],D_0894E078[];
extern void *adxstmf_create(s32,s32);
extern void adx_report_error(char*);

AdxHandle *adxf_create_handle(void) {
    AdxHandle *p = 0;
    AdxHandle *q = D_08B23230;
    AdxHandle *next = D_08B23230;
    do {
        AdxHandle *r = next;
        s8 u;
        next = 0;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        u = q->used;
        next = r + 1;
        q++;
        if (!u) { p = r; break; }
    } while ((s32)q < (s32)(D_08B23230 + 16));
    if (!p) {
        adx_report_error(D_0894E044);
        return 0;
    }
    p->stream = adxstmf_create(0, 256);
    if (!p->stream) {
        adx_report_error(D_0894E078);
        return 0;
    }
    p->size = 512;
    p->active = 1;
    p->used = 1;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    p->flag = 0;
    p->a = 0;
    p->mode = 0;
    return p;
}
