typedef struct QD QD;
typedef struct QV {
    u8 pad[24];
    void (*get)(QD *, s32, s32, void *);
    void (*put)(QD *, s32, void *);
    void (*use)(QD *, s32, void *);
} QV;
struct QD { QV *v; };
typedef struct {
    s32 data;
    s32 pad;
    s32 w, h, au0, au1, au2, au3;
} Frame;
typedef struct VD {
    u8 p0[0x38];
    s32 stride;
    u8 p3c[0x14];
    s32 mode;
    u8 p54[0xb8];
    s32 stream;
    u8 p110[8];
    s32 au[6];
    u8 p130[0x1a4];
    s32 frames;
    QD *queue;
    u8 p2dc[16];
    s32 timestamp, step;
} VD;

extern s32 sceMpegGetAvcAu(void *, s32, void *, void *);
extern s32 sceMpegAvcDecode(void *, void *, s32, void *, void *);
extern s32 sceMpegAvcDecodeYCbCr(void *, void *, void *, void *);
extern s32 sceMpegAvcDecodeDetail(void *, void *);
extern void movie_report_error(char *, s32);
extern char D_08950B90[], D_08950BC0[], D_08950BF8[];

void movie_decode_avc(VD *p) {
    struct {
        Frame *buffer;
        u32 size;
        s32 pad[2];
        s32 detail[16];
        s32 attr;
        s32 output;
        s32 got;
    } l;
    QD *q = p->queue;
    Frame *b;
    s32 r, t;
    q->v->get(q, 0, 0x7fffffff, &l);
    if (l.size < 32) {
        q->v->put(q, 0, &l);
        return;
    }
    b = l.buffer;
    l.output = b->data;
    r = sceMpegGetAvcAu((u8 *)p + 0x80, p->stream, p->au, &l.attr);
    if (r != 0) {
        q->v->put(q, 0, &l);
        return;
    }
    if (p->mode == 5) {
        r = sceMpegAvcDecodeYCbCr((u8 *)p + 0x80, p->au, &l.output, &l.got);
        if (r != 0) {
            movie_report_error(D_08950BF8, r);
            q->v->put(q, 0, &l);
            return;
        }
    } else {
        r = sceMpegAvcDecode((u8 *)p + 0x80, p->au, p->stride, &l.output, &l.got);
        if (r != 0) {
            movie_report_error(D_08950B90, r);
            q->v->put(q, 0, &l);
            return;
        }
    }
    if (l.got == 1) {
        q->v->use(q, 1, &l);
        p->frames++;
        r = sceMpegAvcDecodeDetail((u8 *)p + 0x80, l.detail);
        if (r != 0) {
            movie_report_error(D_08950BC0, r);
            return;
        }
        {
            s32 w = l.detail[2], h = l.detail[3];
            b->au0 = p->au[0];
            t = p->au[1];
            b->w = w;
            b->h = h;
        }
        b->au1 = t;
        if (t == -1) {
            b->au1 = p->timestamp + p->step;
        }
        p->timestamp = b->au1;
        b->au2 = p->au[2];
        b->au3 = p->au[3];
        return;
    }
    q->v->put(q, 0, &l);
}
