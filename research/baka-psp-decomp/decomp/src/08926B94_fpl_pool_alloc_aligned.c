typedef struct Blk { s32 next; s32 units; } Blk;

void *fpl_pool_alloc_aligned(u32 addr, u32 size, u32 align) {
    s32 *heap;
    Blk *prev, *p, *start, *link, *tail;
    s32 units, offset, sz, rest;
    u32 mod;
    static void *lbl = &&found;

    if (addr == 0 || *(s32 *)addr != (s32)(addr - 1)) return 0;
    heap = (s32 *)addr;
    start = (Blk *)heap[5];
    if (size < 8) size = 8;
    units = (size + 7) >> 3;
    units += 1;
    p = (Blk *)start->next;
    prev = start;
    for (;; prev = p, p = (Blk *)p->next) {
        sz = p->units;
        if (sz >= units) {
            link = 0;
            if (sz == units) {
                size = (u32)(p + 1);
                if (align == 0 || size % align == 0) {
                    prev->next = p->next;
                    goto found;
                }
            } else {
                offset = 0;
                if (align == 0) goto plain;
                mod = (u32)(p + (sz - units) + 1) % align;
                if (mod == 0) {
                plain:
                    size = units;
                } else {
                    offset = mod >> 3;
                    size = units + offset;
                    if (sz < (s32)size) goto next;
                    link = p;
                    if (sz == (s32)size) { link = prev; prev->next = p->next; }
                }
                rest = sz - size;
                p->units = rest;
                p += rest;
                size = (u32)(p + 1);
                p->units = units;
                if (offset) {
                    tail = p + units;
                    tail->units = offset;
                    tail->next = link->next;
                    link->next = (s32)tail;
                }
                goto found;
            }
        }
    next:
        size = 0;
        if (p == start) return (void *)size;
    }
found:
    heap[5] = (s32)prev;
    p->next = (s32)heap;
    heap[3] += p->units;
    return (void *)size;
}
