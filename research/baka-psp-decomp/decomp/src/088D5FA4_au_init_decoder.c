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

extern u8 *au_parse_header(u8 *, s32, s32 *, s32 *, s32 *, s32 *, s32 *);

static s32 parse_au(u8 *data, s32 size, s16 *used, s8 *format, s8 *channels, s8 *stride, s8 *bits, s32 *rate, s32 *extra, s32 *valid, s32 *mode) {
    s32 a = 0, b = 0, c = 0, d = 0;
    u8 *end;
    s32 consumed;
    if (size < 8) {
        *used = 0;
        return -1;
    }
    end = au_parse_header(data, size, &a, &b, &c, &d, mode);
    consumed = end - data;
    if (!end) return -1;
    *used = consumed;
    if ((s16)consumed <= 0) return -1;
    *format = -1;
    *rate = a;
    *extra = d;
    *bits = b;
    *channels = c;
    *stride = (*bits * *channels) / 8;
    *valid = 1;
    return 0;
}

s32 au_init_decoder(Decode *p, u8 *data, s32 size) {
    s16 out;
    s32 mode;
    p->state = 1;
    if (parse_au(data, size, &out, &p->c, &p->d, &p->f, &p->e, &p->v14, &p->v18, &p->v10, &mode) < 0) {
        return 0;
    }
    p->v50 = p->e;
    p->v54 = p->f;
    p->v58 = p->v10;
    p->v5c = p->v3c;
    p->v60 = p->v40;
    p->v64 = p->v44;
    p->v98 = 4;
    p->v1c = 0;
    p->v26 = 0;
    p->v24 = 0;
    p->v34 = 0;
    p->v30 = 0;
    p->v2c = 0;
    p->v28 = 0;
    p->v20 = 0;
    p->v8c = 0;
    p->v88 = 0;
    p->v9c = mode;
    return out;
}
