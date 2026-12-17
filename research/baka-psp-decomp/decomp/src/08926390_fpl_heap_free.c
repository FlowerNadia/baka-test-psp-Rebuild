typedef struct HeapBlock {
    struct HeapBlock *next;
    struct HeapBlock *prev;
    s32 active;
    s32 fpl_id;
    u32 size;
} HeapBlock;

typedef struct Heap {
    s32 magic;
    u8 pad04[0x28];
    u32 total_size;
    s32 alloc_count;
    s32 pool_count;
    u8 mutex[0x20];
    HeapBlock head;
} Heap;

extern s32 sceKernelLockLwMutex(void *, s32, void *);
extern s32 sceKernelUnlockLwMutex(void *, s32);
extern s32 sceKernelDeleteFpl(s32);
extern s32 fpl_pool_free(s32 *, void *);
extern s32 fpl_arena_is_empty(s32 *);

s32 fpl_heap_free(Heap *h, void *ptr) {
    s32 ret;
    HeapBlock *b;
    HeapBlock *head;

    if (h == NULL || h->magic != (s32)h + 1) {
        return 0x80000100;
    }
    ret = sceKernelLockLwMutex(h->mutex, 1, NULL);
    if (ret < 0) {
        return ret;
    }
    if (ptr == NULL) {
        sceKernelUnlockLwMutex(h->mutex, 1);
        return 0;
    }
    b = h->head.next;
    head = &h->head;
    for (;;) {
        if (fpl_pool_free(&b->active, ptr) == 0) {
            break;
        }
        if (b == head) {
            goto not_found;
        }
        b = b->next;
    }
    if (b != head) {
        if (fpl_arena_is_empty(&b->active) != 0) {
            b->active = 0;
            h->pool_count--;
            b->next->prev = b->prev;
            h->total_size -= (b->size + 255) & ~255u;
            b->prev->next = b->next;
            sceKernelDeleteFpl(b->fpl_id);
        }
    }
    h->alloc_count--;
    sceKernelUnlockLwMutex(h->mutex, 1);
    return 0;
not_found:
    sceKernelUnlockLwMutex(h->mutex, 1);
    return 0x80000103;
}
