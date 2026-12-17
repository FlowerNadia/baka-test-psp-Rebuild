typedef struct Heap264 { u32 cookie; u8 pad[52]; u8 mutex[32]; } Heap264;
typedef struct Align264 { u32 size, alignment; } Align264;
void *fpl_heap_alloc_with_options(Heap264 *, u32, Align264 *);
s32 fpl_heap_free(Heap264 *, void *);
s32 fpl_heap_query_allocation(Heap264 *, void *, u32 *, s32, u32 *);
void *fpl_heap_move_bytes(void *, void *, u32);
s32 fpl_pool_resize_in_place(u32, void *, u32);
void *fpl_pool_split_allocation(u32, void *, u32);
void *Kernel_Library_1839852A(void *, void *, u32);
s32 sceKernelLockLwMutex(void *, s32, void *);
s32 sceKernelUnlockLwMutex(void *, s32);

void *fpl_heap_realloc_with_options(Heap264 *heap, void *ptr, u32 size, Align264 *opt) {
    u32 oldsize, node;
    u32 align, mask, offset;
    void *mutex;
    void *newptr;
    void *result = 0;

    if (!ptr) return fpl_heap_alloc_with_options(heap, size, opt);
    if (!size) { fpl_heap_free(heap, ptr); return 0; }
    align = 1;
    if (opt) {
        if (opt->size < 8) return 0;
        align = opt->alignment;
        if (!align) return 0;
        if (align & 3) return result;
        result = (void *)((align - 1) & align);
        if (!result) goto validopt;
        result = 0;
        goto done;
    }
validopt:
    if (!heap) { result = 0; goto done; }
    if (heap->cookie != (u32)heap + 1) { result = 0; goto done; }
    mutex = heap->mutex;
    if (sceKernelLockLwMutex(mutex, 1, 0) < 0) return 0;
    if (fpl_heap_query_allocation(heap, ptr, &oldsize, 0, &node) < 0) goto fail;
    mask = align - 1;
    if (!((u32)ptr & mask)) {
        {
            u32 rounded = size + 7;
            rounded = __builtin_allegrex_ins(rounded, 0, 0, 3);
            if (rounded == oldsize) goto same;
        }
        if (size < oldsize) {
            if (oldsize - size < 8) { sceKernelUnlockLwMutex(mutex, 1); return ptr; }
            fpl_pool_resize_in_place(node + 8, ptr, size);
same:
            sceKernelUnlockLwMutex(mutex, 1);
            return ptr;
        }
        if (fpl_pool_resize_in_place(node + 8, ptr, size) == 0) goto same;
    }
    offset = ((((u32)ptr + align - 1) & ~mask) - (u32)ptr);
    if (fpl_pool_resize_in_place(node + 8, ptr, size + offset) == 0) {
        newptr = (u8 *)ptr + offset;
        fpl_heap_move_bytes(newptr, ptr, oldsize < size ? oldsize : size);
        fpl_pool_split_allocation(node + 8, ptr, offset);
        fpl_heap_free(heap, ptr);
    } else {
        newptr = fpl_heap_alloc_with_options(heap, size, opt);
        if (!newptr) goto fail;
        Kernel_Library_1839852A(newptr, ptr, oldsize);
        fpl_heap_free(heap, ptr);
    }
    sceKernelUnlockLwMutex(mutex, 1);
    return newptr;
fail:
    sceKernelUnlockLwMutex(mutex, 1);
    return 0;
done:
    return result;
}
