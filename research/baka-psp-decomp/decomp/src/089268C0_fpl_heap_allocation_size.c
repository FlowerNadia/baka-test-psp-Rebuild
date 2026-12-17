extern s32 fpl_heap_query_allocation(void*, s32, s32*, s32, s32);

s32 fpl_heap_allocation_size(void *a, s32 b) {
    s32 out;
    s32 r = 0x80000103;
    if (__builtin_expect(b != 0, 1)) {
        s32 t = fpl_heap_query_allocation(a, b, &out, 0, 0);
        r = out;
        if (t < 0) r = t;
    }
    return r;
}
