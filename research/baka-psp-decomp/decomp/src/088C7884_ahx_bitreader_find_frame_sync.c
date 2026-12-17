typedef struct IO IO;
typedef struct {
    void *pad[9];
    s32 (*check)(IO *, s32);
} VT;
struct IO {
    VT *vt;
};
typedef struct {
    s32 pad;
    IO *io;
    s32 bits;
    long avail;
    long pos;
    s32 x14;
    s32 x18;
    void *buf;
    s32 x20;
    s32 pending;
} BR;

extern void ahx_bitreader_refill(BR *);
extern s32 ahx_bit_masks[];

static void skipbits(BR *p, s32 n) {
    if (p->avail < n)
        ahx_bitreader_refill(p);
    if (p->avail < n) {
        p->pos += p->avail;
        p->avail = 0;
    } else {
        p->avail -= n;
        p->pos += n;
    }
}

static s32 readbits(BR *p, s32 n) {
    s32 r;
    if (p->avail < n)
        ahx_bitreader_refill(p);
    if (p->avail < n) {
        p->pos += p->avail;
        p->avail = 0;
        return 0;
    }
    {
        s32 pos = p->pos;
        s32 remaining = p->avail - n;
        r = p->bits;
        r >>= remaining;
        p->avail = remaining;
        r &= ahx_bit_masks[n];
        p->pos = pos + n;
    }
    return r;
}

static s32 available(BR *p) {
    s32 r;
    if (p->io->vt->check(p->io, 1) || p->avail || p->pending)
        r = 1;
    else
        r = 0;
    return r;
}

s32 ahx_bitreader_find_frame_sync(BR *p) {
    s32 code;
    if (p->pos & 7) {
        skipbits(p, 8 - (p->pos & 7));
    }
    code = readbits(p, 12);
    while (available(p)) {
        if ((code & 0xfff) == 0xfff)
            return 1;
        if (code == (s32)0x8001000c)
            return 2;
        code <<= 4;
        code |= readbits(p, 4);
    }
    return -1;
}
