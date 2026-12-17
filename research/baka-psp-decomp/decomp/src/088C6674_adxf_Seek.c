typedef struct {s8 kind,type;u8 p2,p3;void *h;s32 v8,size,pos;} AdxfSeek;
typedef struct {u8 op,phase;u16 serial;s32 file;s32 offset,mode;} SeekLog;
extern SeekLog D_08B23970[16];
extern s32 D_08B23A90;
extern u16 D_08B23A70[];
extern char D_0894E654[],D_0894E67C[];
void adx_report_error(char*);
void adxf_Stop(AdxfSeek*);
s32 adxf_get_size_sectors_internal(AdxfSeek*);

static inline void log_event(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 v = D_08B23A90;
    s32 q = v + ((u32)(v >> 31) >> 28);
    s32 n;
    SeekLog *p;
    SeekLog *base = D_08B23970;
    q &= ~15u;
    n = v - q;
    p = &base[n];
    D_08B23A90 = n;
    if (b == 0) D_08B23A70[a]++;
    p->op = a;
    p->phase = b;
    p->serial = D_08B23A70[a];
    p->file = c;
    p->offset = d;
    p->mode = e;
    D_08B23A90++;
}

s32 adxf_Seek(AdxfSeek *p, s32 off, s32 mode) {
    if (!p) {
        adx_report_error(D_0894E67C);
        return -3;
    }
    log_event(6, 0, (s32)p, off, mode);
    if (p->size == 0xfffff) p->size = adxf_get_size_sectors_internal(p);
    if (p->type == 2) adxf_Stop(p);
    if (mode == 0) p->pos = off;
    else if (mode == 1) p->pos += off;
    else if (mode == 2) p->pos = p->size + off;
    else {
        adx_report_error(D_0894E654);
        return -3;
    }
    if (p->pos < 0) p->pos = 0;
    else if (p->size < p->pos) p->pos = p->size;
    log_event(6, 1, (s32)p, off, mode);
    return p->pos;
}
