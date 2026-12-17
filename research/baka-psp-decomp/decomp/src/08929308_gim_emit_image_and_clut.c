typedef struct Tex {
    u32 magic;
    u16 format, flags, width, height, bits, stride;
    u8 pad10[8];
    u32 table;
    u8 pad1c[12];
    u16 mipmode, levels, pad2c, frames;
} Tex;

typedef struct Pair {
    Tex *texture;
    Tex *palette;
} Pair;

typedef struct Obj {
    s32 id, mode, flags;
    Tex *texture, *palette;
    void *p14;
    Pair *pair;
    s16 width, palwidth;
    u8 pad20[0x24];
    s32 frame, frame2, palframe, palframe2;
    u8 pad54[0x10];
    s32 shift, mask, start;
} Obj;

#define MODFRAME(dst, n, d) do { s32 _r = (n) % (d); (dst) = _r < 0 ? _r + (d) : _r; } while (0)

static inline s32 log2_u32(u32 v) {
    return 31 - __builtin_allegrex_clz(v);
}

static inline s32 next_pow2(s32 v) {
    return 1 << (32 - __builtin_allegrex_clz((u32)(v - 1)));
}

static inline void sendCmd(u32 **out, u32 cmd, u32 arg) {
    *(*out)++ = (cmd << 24) | arg;
}

static inline void sendTexMode(u32 **out, u32 fmt, u32 maxLevel, u32 swizzle, u32 flags) {
    sendCmd(out, 0xC2, ((maxLevel << 16) | (swizzle << 8)) | flags);
    sendCmd(out, 0xC3, fmt);
}

static inline void sendTexImage(u32 **out, s32 level, s32 w, s32 h, s32 tbw, void *ptr) {
    u32 addr = (u32)ptr;
    u32 a = (0xA0 + level) << 24;
    u32 b = (0xA8 + level) << 24;
    u32 c = (0xB8 + level) << 24;
    *(*out)++ = a | (addr & 0xFFFFFF);
    *(*out)++ = (b | (((addr >> 24) & 0xF) << 16)) | tbw;
    *(*out)++ = (c | (log2_u32(h) << 8)) | log2_u32(w);
}

static inline void sendTexImageLog(u32 **out, s32 level, s32 lw, s32 lh, s32 tbw, void *ptr) {
    u32 addr = (u32)ptr;
    u32 a = (0xA0 + level) << 24;
    u32 b = (0xA8 + level) << 24;
    u32 c = (0xB8 + level) << 24;
    *(*out)++ = a | (addr & 0xFFFFFF);
    *(*out)++ = (b | (((addr >> 24) & 0xF) << 16)) | tbw;
    *(*out)++ = (c | (lh << 8)) | lw;
}

static inline void sendMipImage(u32 **out, s32 level, s32 w, s32 h, s32 tbw, void *ptr) {
    u32 addr = (u32)ptr;
    u32 a = (0xA0 + level) << 24;
    u32 b = (0xA8 + level) << 24;
    u32 c = (0xB8 + level) << 24;
    u32 hi = b | (((addr >> 24) & 0xF) << 16);
    u32 sz = c | (log2_u32(h) << 8);
    u32 lo = a | (addr & 0xFFFFFF);
    u32 *p = *out;
    sz |= log2_u32(w);
    *p++ = lo;
    p[1] = sz;
    p[0] = hi | tbw;
    *out = p + 2;
}

static inline void sendClutMode(u32 **out, Obj *o, Tex *pal) {
    u32 mask = o->mask << 8;
    u32 start = o->start << 16;
    u32 shift = o->shift << 2;
    sendCmd(out, 0xC5, start | mask | shift | pal->format);
}

static inline void sendClutLoad(u32 **out, u32 addr, s32 blocks) {
    sendCmd(out, 0xB0, addr & 0xFFFFFF);
    sendCmd(out, 0xB1, ((addr >> 24) & 0xF) << 16);
    sendCmd(out, 0xC4, blocks);
}

s32 gim_emit_image_and_clut(Obj *o, u32 **out, u32 end) {
    Tex *t, *pal;
    s32 mode;

    if (!o) return 0;
    if (end < (u32)((u8 *)(*out) + 0x88)) return 0;

    t = o->pair ? o->pair->texture : o->texture;
    pal = o->pair ? o->pair->palette : o->palette;
    mode = o->mode;

    if (mode == 0) {
        if (t) {
            sendTexMode(out, t->format, 0, 0, t->flags);
            sendTexImage(out, 0, t->width, t->height, o->width, *(void **)((u8 *)t + t->table));
        }
        sendCmd(out, 0xCB, 0);
        if (pal) {
            sendClutMode(out, o, pal);
            sendClutLoad(out, *(u32 *)((u8 *)pal + pal->table), o->palwidth);
        }
        return 1;
    }

    if (t) {
        s32 width = t->width;
        s32 align = (t->stride * 8) / t->bits - 1;
        s32 w = next_pow2(width);
        s32 h = next_pow2(t->height);
        s32 levels = t->levels;
        s32 frames = t->frames;
        void **table = (void **)((u8 *)t + t->table);
        s32 f;
        void *addr;

        MODFRAME(f, o->frame, frames);

        if (o->flags & 1) {
            s32 lw, lh;
            addr = table[f * levels];
            sendTexMode(out, t->format, 1, (mode >> 3) & 1, t->flags);
            width = (width + align) & ~align;
            lw = log2_u32(w);
            lh = log2_u32(h);
            sendTexImageLog(out, 0, lw, lh, width, addr);
            MODFRAME(f, o->frame2, frames);
            addr = table[f * levels];
            sendTexImageLog(out, 1, lw, lh, width, addr);
        } else {
            s32 i;
            table += f * levels;
            sendTexMode(out, t->format, levels - 1, (mode >> 2) & 1, t->flags);
            for (i = 0; i < levels; i++) {
                addr = *table++;
                sendMipImage(out, i, w, h, (width + align) & ~align, addr);
                if (t->mipmode == 1) {
                    width = (width + 1) / 2;
                    w = (w + 1) / 2;
                    h = (h + 1) / 2;
                }
            }
        }
        sendCmd(out, 0xCB, 0);
    }

    if (pal) {
        s32 frames, levels, f;
        u32 *table;
        sendClutMode(out, o, pal);
        frames = pal->frames;
        levels = pal->levels;
        table = (u32 *)((u8 *)pal + pal->table);
        MODFRAME(f, o->palframe, frames);
        if (!(o->flags & 1)) {
            sendClutLoad(out, table[f * levels], o->palwidth);
        } else {
            s32 n = pal->width >> 4;
            s32 f2;
            if (pal->format == 3) n *= 2;
            MODFRAME(f2, o->palframe2, frames);
            if (f2 == f + 1 && levels == 1 && n <= 16) {
                sendClutLoad(out, table[f * levels], n * 2);
            } else {
                u32 a2 = table[f2 * levels] - n * 32;
                u32 a1 = table[f * levels];
                sendClutLoad(out, a2, n * 2);
                sendClutLoad(out, a1, n);
            }
        }
    }

    return 1;
}
