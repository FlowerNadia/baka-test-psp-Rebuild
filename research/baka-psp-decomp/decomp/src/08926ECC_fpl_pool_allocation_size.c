typedef struct {
    u32 magic;
    u32 pad;
    u32 size;
} Heap;

typedef struct {
    Heap *owner;
    u32 blocks;
} BlockHdr;

s32 fpl_pool_allocation_size(Heap *heap, void *ptr) {
    BlockHdr *hdr = (BlockHdr *)ptr - 1;

    if (heap == NULL || heap->magic != (u32)heap - 1) {
        return -4;
    }
    if (ptr == NULL) {
        return -1;
    }
    if ((u32)hdr < (u32)heap + 0x18 || (u32)hdr >= (u32)heap + heap->size) {
        return -2;
    }
    if (hdr->owner != heap) {
        return 0;
    }
    return hdr->blocks * 8 - 8;
}
