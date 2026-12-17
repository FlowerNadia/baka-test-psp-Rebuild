typedef struct Buf {
    s32 data;
    s32 count;
} Buf;

typedef struct Obj {
    s32 x0, valid, x8, used, read, x14, x18, base, size, limit, x28, readtotal, x30, usedtotal;
    void (*error)(s32, s32);
    s32 errarg;
    void (*cb)(s32, Buf *);
    s32 cbarg;
} Obj;

extern void sj_lock(void), sj_unlock(void), sj_report_error(char *);
extern char *crw_strcpy_ignoring_capacity(char *, s32, char *), *crw_strcat_ignoring_capacity(char *, s32, char *);
extern void *libc_copy_bytes(s32, s32, s32);
extern char D_0894C66C[], D_0894C678[], D_0894C4B4[], D_0894C4D4[];

static inline void error(char *b, char *code, char *reason) {
    crw_strcpy_ignoring_capacity(b, 64, code);
    crw_strcat_ignoring_capacity(b, 64, reason);
    sj_report_error(b);
}

void sjrbf_put_chunk(Obj *o, s32 mode, Buf *b) {
    char nullmsg[64], invalidmsg[64];

    if (!o) {
        error(nullmsg, D_0894C678, D_0894C4D4);
        return;
    }
    if (!o->valid) {
        error(invalidmsg, D_0894C66C, D_0894C4B4);
        return;
    }
    if (b->count <= 0 || !b->data) {
        return;
    }
    if (mode == 1) {
        s32 off;
        if (o->cb) {
            o->cb(o->cbarg, b);
        }
        off = b->data - o->base;
        if (off < o->limit) {
            s32 first = o->limit - off;
            s32 amount = b->count < first ? b->count : first;
            libc_copy_bytes(o->base + (o->size + off), b->data, amount);
        }
        off = (b->data - o->base) + b->count;
        if (o->size < off) {
            s32 excess = off - o->size;
            s32 amount = b->count < excess ? b->count : excess;
            libc_copy_bytes(o->base, o->base + (off - amount), amount);
        }
        sj_lock();
        o->used += b->count;
        o->usedtotal += b->count;
        sj_unlock();
    } else if (mode == 0) {
        sj_lock();
        o->read += b->count;
        o->readtotal += b->count;
        sj_unlock();
    } else {
        sj_lock();
        b->count = 0;
        b->data = 0;
        sj_unlock();
        if (o->error) {
            o->error(o->errarg, -3);
        }
    }
}
