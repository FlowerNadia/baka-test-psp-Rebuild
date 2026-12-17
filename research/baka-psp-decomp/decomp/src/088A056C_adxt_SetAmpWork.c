extern char D_08949F28[];
extern char D_08949F60[];
extern void adxt_feed_amplitude_pcm(void);
extern s32 sjrbf_create(u8 *, s32, s32);
extern void *adxt_peak_create(s32, void **, void **);
extern void adxt_peak_destroy(void *);
extern void adxsjd_set_pcm_callback(void *, void *, void *);
extern void ahx_stream_set_pcm_callback(void *, s32, s32);
extern void adx_report_error(char *);

typedef struct Stream Stream;
typedef struct Methods {
    void *pad[3];
    void (*destroy)(Stream *);
} Methods;
struct Stream { Methods *vt; };

typedef struct {
    u8 pad0[0x70];
    s32 small[2];
} SmallBase;

typedef struct {
    s8 pad0[3];
    s8 nch;
    s32 *decoder;
    u8 pad8[0x6C];
    void *work;
    s32 small[2];
    s32 large[2];
} Adxt;

void adxt_SetAmpWork(Adxt *p, u8 *mem, s32 size) {
    s32 n, i, stride;
    SmallBase *q;

    if (p == NULL || mem == NULL) {
        adx_report_error(D_08949F60);
        return;
    }
    n = p->nch;
    if (size < n * 0x61580) {
        adx_report_error(D_08949F28);
        return;
    }
    if (p->work != NULL) {
        void *w = p->work;
        p->work = NULL;
        adxt_peak_destroy(w);
        for (i = 0; i < n; i++) {
            s32 o;
            q = (SmallBase *)((u8 *)p + 8);
            o = q->small[i];
            if (__builtin_expect(o != 0, 0)) {
                q->small[i] = 0;
                ((Stream *)o)->vt->destroy((Stream *)o);
            }
            o = p->large[i];
            if (__builtin_expect(o != 0, 0)) {
                p->large[i] = 0;
                ((Stream *)o)->vt->destroy((Stream *)o);
            }
        }
    }
    stride = 0x56220;
    for (i = 0; i < n; i++) {
        q = (SmallBase *)((u8 *)p + 8);
        q->small[i] = sjrbf_create(mem, 0xAC60, 0x700);
        mem += 0xB360;
        p->large[i] = sjrbf_create(mem, stride, 0);
        mem += stride;
    }
    p->work = adxt_peak_create(n, (void **)p->small, (void **)p->large);
    adxsjd_set_pcm_callback(p->decoder, adxt_feed_amplitude_pcm, p);
    {
        s32 *d = p->decoder;
        s32 *parent = (s32 *)d[1];
        void *x = (void *)parent[0x2E];
        if (x != NULL) {
            ahx_stream_set_pcm_callback(x, d[22], d[23]);
        }
    }
}
