typedef struct Chunk {
    u32 prev_size;
    u32 size;
    struct Chunk *fd;
    struct Chunk *bk;
} Chunk;

extern Chunk D_0895C720;
extern s32 D_0895CB2C;
extern u32 D_0895CB30;
extern u32 D_0895CB34;
extern u32 D_0895CB38;
extern u32 D_0895CB3C;
extern s32 libc_sbrk_reentrant(s32 *, s32);
extern void runtime_heap_free(s32 *, void *);

void runtime_heap_extend_top(s32 *reent, s32 nb) {
    Chunk *old_top = D_0895C720.fd;
    u32 old_size = old_top->size & ~3U;
    u8 *old_end = (u8 *)old_top + old_size;
    u32 old_sbrk_base = D_0895CB30;
    u32 sbrk_size = nb + D_0895CB2C + 16;
    u32 pagesz = 4096;
    u32 brk;

    if (old_sbrk_base != (u32)-1) {
        sbrk_size = (sbrk_size + pagesz - 1) & ~(pagesz - 1);
    }

    brk = (u32)libc_sbrk_reentrant(reent, sbrk_size);
    if (brk == (u32)-1 || (brk < (u32)old_end && old_top != &D_0895C720)) {
        return;
    }

    D_0895CB3C += sbrk_size;
    if (brk == (u32)old_end) {
        D_0895C720.fd->size = (old_size + sbrk_size) | 1;
    } else {
        u32 front_misalign;
        u32 end_misalign;
        s32 correction;
        u32 snd_brk;

        if (D_0895CB30 == (u32)-1) {
            D_0895CB30 = brk;
        } else {
            D_0895CB3C += brk - (u32)old_end;
        }

        front_misalign = (brk + 8) & 15;
        if (front_misalign > 0) {
            correction = 16 - front_misalign;
            brk += correction;
        } else {
            correction = 0;
        }

        end_misalign = (brk + sbrk_size) & (pagesz - 1);
        correction += (s32)pagesz - (s32)end_misalign;
        snd_brk = (u32)libc_sbrk_reentrant(reent, correction);
        if (snd_brk == (u32)-1) {
            D_0895CB3C -= (brk - (correction - (pagesz - end_misalign))) - (u32)old_end;
            libc_sbrk_reentrant(reent, -(s32)sbrk_size);
            D_0895CB30 = old_sbrk_base;
            return;
        }

        D_0895CB3C += correction;
        D_0895C720.fd = (Chunk *)brk;
        D_0895C720.fd->size = (snd_brk - brk + correction) | 1;

        if (old_top != &D_0895C720) {
            u32 off;
            if (old_size < 16) {
                D_0895C720.fd->size = 1;
                return;
            }
            old_size = (old_size - 12) & ~15U;
            old_top->size = (old_top->size & 1) | old_size;
            ((Chunk *)((u8 *)old_top + old_size))->size = 5;
            off = old_size + 4;
            ((Chunk *)((u8 *)old_top + off))->size = 5;
            if (old_size >= 16) {
                runtime_heap_free(reent, (u8 *)old_top + 8);
            }
        }
    }

    if (D_0895CB3C > D_0895CB34) {
        D_0895CB34 = D_0895CB3C;
    }
    if (D_0895CB3C > D_0895CB38) {
        D_0895CB38 = D_0895CB3C;
    }
}
