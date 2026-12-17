extern const char D_0894CA38[];
extern const char D_0894CA68[];
extern const char D_0894CAA0[];
extern const char D_0894CAE4[];
extern const char D_0894CB20[];
extern const char D_0894CB58[];
extern const char D_0894CB90[];

extern void acs_report_error(const char *);
extern void acssnd_reset_fields(void *);
extern void acssnd_finish(void *);
extern void *memset(void *, s32, u32);
extern void *ACSFDR_Create(u8 *, s32);

typedef struct O7 O7;
struct O7 {
    struct {
        s32 (*init)(O7 *, s32 *, u8 *, s32);
    } *v;
};

extern O7 *ACSSBAIX_Create(u8 *, s32);
extern O7 *ACSSBADX_Create(u8 *, s32);

typedef struct {
    s32 channels;
    s32 samples;
    s32 rate;
    s32 aix;
    s32 adx;
    s32 pad14;
    s32 dual;
    s32 mode;
    s32 extra;
    s32 layout;
} P7;

typedef struct {
    O7 *slots[2];
    s32 active;
    s32 pad0C;
    s32 pos;
    s32 pad14;
    struct {
        s32 obj;
        s32 pad;
        void *fdr;
    } rec[2];
    s32 pad30;
    s32 buf1;
    u8 pad38[0x20];
    s32 ready;
    s32 busy;
    s32 pad60;
    s32 is_dual;
    u8 pad68[0x0C];
    s32 extra;
    s32 buf;
    s32 pad7C;
    P7 cfg;
    s32 count;
    u8 padAC[0x1C];
    s32 ptr;
} B7;

#define F7(p, T, off) (*(T *)((u8 *)(p) + (off)))

static inline s32 align7(s32 n) {
    s32 t = n + 2048;
    t = t + ((u32)(t >> 31) >> 21);
    t = __builtin_allegrex_ins(t, 0, 0, 11);
    return t;
}

s32 ACSSND_Init(B7 *base, P7 *p, u8 *memory, s32 capacity) {
    s32 opts[3];
    s32 offset = 0;
    s32 count;

    if (base->ready == 1 || base->busy == 1) {
        acs_report_error(D_0894CA38);
        return 0;
    }

    acssnd_reset_fields(base);
    base->busy = 1;
    base->cfg = *p;

    opts[0] = p->samples;
    opts[1] = 0;
    opts[2] = 0;
    if (p->mode == 1) {
        opts[1] = p->aix;
    } else {
        opts[1] = 1;
    }
    opts[2] = p->layout;

    if (p->dual == 1) {
        base->is_dual = 1;
        base->count = 2;
    } else {
        base->count = 1;
        base->is_dual = 0;
    }

    {
        s32 i = 0;
        if (__builtin_expect((count = base->count) > 0, 1)) {
            u8 *r = (u8 *)base + 0x20;
            do {
                O7 *obj;
                s32 bytes;
                if (p->mode != 0) {
                    obj = ACSSBAIX_Create(memory + offset, 16);
                    base->slots[i] = obj;
                    if (!obj) {
                        acs_report_error(D_0894CB20);
                        acssnd_finish(base);
                        return 0;
                    }
                    offset += 16;
                    if (p->layout) {
                        s32 n = (p->rate / 1000 * 25000 / 44) * (p->channels + 1);
                        bytes = (align7(n) + 0x40e4) * p->aix + 64;
                    } else {
                        s32 n = (p->samples * (p->rate / 1000) * 25000 / 44) * (p->channels + 1);
                        bytes = (align7(n) + 36 + p->samples * 0x40c0) * p->aix + 64;
                    }
                    if (!base->slots[i]->v->init(base->slots[i], opts, memory + offset, bytes)) {
                        acs_report_error(D_0894CA68);
                        acssnd_finish(base);
                        return 0;
                    }
                    obj = base->slots[i];
                } else {
                    obj = ACSSBADX_Create(memory + offset, 12);
                    base->slots[i] = obj;
                    if (!obj) {
                        acs_report_error(D_0894CB90);
                        acssnd_finish(base);
                        return 0;
                    }
                    offset += 12;
                    if (p->layout) {
                        s32 n = (p->rate / 1000 * 25000 / 44) * (p->channels + 1);
                        bytes = (align7(n) + 36) * p->adx + 0x4100;
                    } else {
                        s32 n = (p->samples * (p->rate / 1000) * 25000 / 44) * (p->channels + 1);
                        bytes = (align7(n) + 36) * p->adx + p->samples * 0x40c0 + 64;
                    }
                    if (!base->slots[i]->v->init(base->slots[i], opts, memory + offset, bytes)) {
                        acs_report_error(D_0894CB58);
                        acssnd_finish(base);
                        return 0;
                    }
                    obj = base->slots[i];
                }
                offset += bytes;
                F7(r, O7 *, -8) = obj;
                F7(r, void *, 0) = ACSFDR_Create(memory + offset, 68);
                if (!F7(r, void *, 0)) {
                    acs_report_error(D_0894CAE4);
                    acssnd_finish(base);
                    return 0;
                }
                offset += 68;
                i++;
                r += 12;
            } while (i < (count = base->count));
        }
    }
    base->pos = 0;
    base->active = base->rec[0].obj;
    if (p->extra == 1) {
        base->extra = (s32)(memory + offset);
        offset += count * 0x1800;
    }
    base->buf = (s32)(memory + offset);
    base->buf1 = (s32)(memory + offset);
    offset += 256;
    if (p->mode == 1) {
        u8 *dst = memory + offset;
        s32 clear_bytes;
        base->ptr = (s32)dst;
        clear_bytes = p->aix * 4;
        offset += clear_bytes;
        memset(dst, 0, clear_bytes);
    }
    if (capacity < offset) {
        acs_report_error(D_0894CAA0);
        acssnd_finish(base);
        return 0;
    }
    base->ready = 1;
    base->busy = 0;
    return 1;
}