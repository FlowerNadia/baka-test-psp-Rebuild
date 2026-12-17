typedef struct PoolB32 { s8 used; u8 flag; u8 pad[10]; s32 rate,a,b,c,d; void *handle; s32 extra; } PoolB32;
extern PoolB32 pspm_resamplers[32];
extern void *rcv_create(void);
extern void rcv_set_output_rate(void*,s32),rcv_set_max_output_samples(void*,s32),rcv_set_min_output_samples(void*,s32),rcv_set_input_rate(void*,s32);
PoolB32 *pspm_resampler_create(void) {
    PoolB32 *p = 0;
    PoolB32 *q = pspm_resamplers;
    s32 i = 0;
    PoolB32 *next = pspm_resamplers;
    for (; i < 32; i += 8) {
        PoolB32 *r = next;
        s8 u;
        next = 0;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        if (!q->used) { p = r; break; } q++; r++;
        u = q->used; next = r + 1; q++;
        if (!u) { p = r; break; }
    }
    if (p) {
        p->handle = rcv_create();
        if (!p->handle) {
            __builtin_memset(p, 0, 40);
            return 0;
        }
        rcv_set_output_rate(p->handle, 44100);
        rcv_set_max_output_samples(p->handle, 512);
        rcv_set_min_output_samples(p->handle, 32);
        rcv_set_input_rate(p->handle, 44100);
        p->rate = 44100;
        p->c = 0;
        p->a = 0;
        p->d = 0;
        p->b = 0;
        p->flag = 0;
        p->extra = 0;
        p->used = 1;
        return p;
    }
    return 0;
}