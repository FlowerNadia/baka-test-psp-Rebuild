typedef struct {
    s16 pad0, state;
    u8 pad4[8];
    s8 c, d, e, f;
    s32 v10, v14, v18;
    s16 v1c, p1e;
    s32 v20;
    s16 v24, v26;
    s32 v28, v2c, v30, v34, v38, v3c, v40, v44, v48, v4c;
    s32 v50, v54, v58, v5c, v60, v64;
    u8 p68[0x20];
    s32 v88, v8c;
    u8 p90[8];
    s16 v98, p9a, v9c;
} Decode;

extern u8 *parse_aiff_header(u8 *, s32 *, s32 *, s32 *, s32 *);

static void finish_wav(s32 *pa, s32 *pb, s32 *pc, s32 *pd, s8 *format, s8 *bits, s8 *stride, s8 *channels, s32 *rate, s32 *extra, s32 *valid) {
    *rate = *pa;
    *extra = *pd;
    *format = -1;
    *channels = *pb;
    *bits = *pc;
    *stride = (*channels * *bits) / 8;
    *valid = 1;
}

s32 aiff_init_decoder(Decode *p, u8 *data, s32 size) {
    struct { s16 out; s16 pad; s32 a, b, c, d; } x;
    u8 *end;
    s32 consumed;

    p->state = 1;
    x.a = 0;
    x.b = 0;
    x.c = 0;
    x.d = 0;
    if (size < 4096) {
        x.out = 0;
        goto fail;
    }
    end = parse_aiff_header(data, &x.a, &x.b, &x.c, &x.d);
    consumed = end - data;
    if (!end) goto fail;
    x.out = consumed;
    if ((s16)consumed <= 0) goto fail;

    finish_wav(&x.a, &x.b, &x.c, &x.d, &p->c, &p->d, &p->f, &p->e, &p->v14, &p->v18, &p->v10);

    p->v50 = p->e;
    p->v54 = p->f;
    p->v5c = p->v3c;
    p->v60 = p->v40;
    p->v64 = p->v44;
    p->v98 = 3;
    p->v1c = 0;
    p->v26 = 0;
    p->v24 = 0;
    p->v34 = 0;
    p->v30 = 0;
    p->v2c = 0;
    p->v28 = 0;
    p->v20 = 0;
    p->v58 = p->v10;
    p->v8c = 0;
    p->v88 = 0;
    if (p->d == 8) {
        p->v9c = 1;
    } else {
        p->v9c = 0;
    }
    return x.out;
fail:
    return 0;
}