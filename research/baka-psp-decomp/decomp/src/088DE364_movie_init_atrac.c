typedef struct {
    u8 p[0x4c];
    s32 limit;
    u32 pad;
    u32 pos;
    s32 used;
    s32 active;
    u8 p60[0x20];
    u8 mpeg[0x90];
    s32 stream;
    u8 p114[0x44];
    u8 au[0x44];
    s32 size;
    void *buffer;
    s32 es;
} Movie;

extern char D_08950930[], D_08950A38[], D_08951040[], D_08951078[], D_089510A4[], D_089510DC[];
extern s32 sceMpegRegistStream(void *, s32, s32);
extern s32 sceMpegQueryAtracEsSize(void *, void *, void *);
extern s32 sceMpegInitAu(void *, void *, void *);
extern s32 movie_allocation_span(Movie *, s32, u32, char *) __attribute__((const));
extern void movie_report_error(char *, ...);

static void my_malloc(Movie *p, void **out, s32 size, u32 align, char *name) {
    u32 ptr;
    s32 n = movie_allocation_span(p, size, align, name);
    p->used += n;
    if (p->used > p->limit) {
        movie_report_error(D_08950A38, name);
        ptr = 0;
    } else {
        ptr = ((p->pos + align - 1) / align) * align;
        p->pos += n;
    }
    *out = (void *)ptr;
}

s32 movie_init_atrac(Movie *p) {
    s32 ret;

    if (p->active == 0) {
        return 0;
    }
    p->stream = sceMpegRegistStream(p->mpeg, 1, 0);
    if (p->stream == 0) {
        movie_report_error(D_089510DC, 0);
        return -1;
    }
    ret = sceMpegQueryAtracEsSize(p->mpeg, &p->es, &p->size);
    if (ret != 0) {
        movie_report_error(D_08951040, ret);
        return -1;
    }
    if (p->size > 0x2000) {
        movie_report_error(D_089510A4, p->size);
        return -1;
    }
    my_malloc(p, &p->buffer, p->es, 8, D_08950930);
    ret = sceMpegInitAu(p->mpeg, p->buffer, p->au);
    if (ret != 0) {
        movie_report_error(D_08951078, ret);
        return -1;
    }
    return 0;
}
