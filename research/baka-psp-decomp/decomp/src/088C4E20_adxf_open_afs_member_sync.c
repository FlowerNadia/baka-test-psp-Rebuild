typedef struct {
    s8 a;
    s8 b;
    u16 serial;
    s32 c;
    s32 d;
    s32 e;
} Rec;

typedef struct {
    u8 p0[4];
    s32 handle;
    u8 p8[4];
    s32 size;
    s32 pos;
    u8 p14[24];
    s32 mode;
    s32 other;
} File;

extern Rec D_08B23970[];
extern u16 D_08B23A70[];
extern s32 D_08B23A90;
extern void adxf_enter(void);
extern void adxf_leave(void);
extern File *adxf_create_handle(void);
extern s32 adxf_resolve_member_info(s32, s32, void *, s32 *, s32 *, s32 *, s32 *);
extern s32 adxf_partition_path_ptr(s32);
extern void adxstmf_open_range_sync(s32, s32, s32, s32, s64);
extern s32 adxstmf_get_state(s32);
extern void adxstmf_close_sync(s32);
extern void adxf_close_internal(File *);

static inline void log_event(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 v = D_08B23A90;
    s32 q = v + ((u32)(v >> 31) >> 28);
    s32 n;
    Rec *p;

    q &= ~15U;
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

File *adxf_open_afs_member_sync(s32 a, s32 b) {
    File *f;
    struct {
        vs32 dev;
        vs32 off;
        s32 sz;
        s32 len;
    } info;

    adxf_enter();
    log_event(2, 0, a, b, -1);
    f = adxf_create_handle();
    if (f != NULL) {
        if (adxf_resolve_member_info(a, b, NULL, (s32 *)&info.dev, (s32 *)&info.off, &info.sz, &info.len) < 0) {
            goto fail;
        }
        {
            s32 off = info.off;
            s32 dev = info.dev;
            s32 name;
            s64 len;
            f->pos = 0;
            f->other = dev;
            f->mode = off;
            name = adxf_partition_path_ptr(a);
            len = info.len;
            f->size = info.sz;
            adxstmf_open_range_sync(f->handle, name, dev, off, len);
        }
        if (adxstmf_get_state(f->handle) == 4) {
            adxstmf_close_sync(f->handle);
        fail:
            adxf_close_internal(f);
            f = NULL;
        }
    }
    log_event(2, 1, a, b, -1);
    adxf_leave();
    return f;
}
