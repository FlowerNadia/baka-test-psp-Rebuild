extern void gmo_free_pool0(void *);
extern void *gmo_alloc_pool0(s32);
extern void *memset(void *, s32, s32);
extern void *libc_copy_bytes(void *, void *, s32);

s32 gmo_grow_pointer_table(void **p, s32 oldCount, s32 count) {
    if (oldCount >= count) {
        return 1;
    } else {
        void *old = *p;
        s32 newSize = count * 4;
        void *q = gmo_alloc_pool0(newSize);
        if (!q) {
            return 0;
        }
        memset(q, 0, newSize);
        {
            s32 oldSize = oldCount * 4;
            libc_copy_bytes(q, old, oldSize);
        }
        *p = q;
        gmo_free_pool0(old);
        return 1;
    }
}