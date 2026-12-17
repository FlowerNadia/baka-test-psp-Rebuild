typedef struct {
    u8 pad[8];
    void *file;
    u8 padc[0x30];
    s16 capacity;
    s16 reload;
} Reload5;

extern void adx_enter_noop(void);
extern void adx_leave_noop(void);
extern void adx_report_error(char *);
extern void adxstmf_set_refill_limits(void *, s32, s32);
extern char D_0894A2D4[];

void adxt_SetReloadTime(Reload5 *p, s32 b, s32 c, volatile f32 time) {
    volatile f32 value;
    f32 scale;
    adx_enter_noop();
    value = time;
    scale = (f32)c;
    if (!p) {
        adx_report_error(D_0894A2D4);
    } else {
        s32 n = (((s32)(value * scale) / 32) * b * 18) / 2048;
        s32 m = n < p->capacity ? n : p->capacity;
        p->reload = m;
        if (p->file) {
            adxstmf_set_refill_limits(p->file, (s16)m * 2048, p->capacity * 2048);
        }
    }
    adx_leave_noop();
}
