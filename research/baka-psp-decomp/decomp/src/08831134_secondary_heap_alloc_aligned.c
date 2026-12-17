extern s32 secondary_heap_handle;
extern s32 fpl_heap_alloc_with_options(s32, s32, void *, s32);

s32 secondary_heap_alloc_aligned(s32 a, s32 b) {
    struct { s32 size, value; } x;
    register s32 heap = secondary_heap_handle;
    register s32 align = b;
    register s32 size = a;
    if (heap) {
        s32 n = 8;
        x.value = align;
        x.size = n;
        return fpl_heap_alloc_with_options(heap, size, &x, n);
    }
    return 0;
}