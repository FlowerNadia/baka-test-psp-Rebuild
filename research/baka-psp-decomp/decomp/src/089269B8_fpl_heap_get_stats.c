extern s32 sceKernelLockLwMutex(void*,s32,void*);
extern s32 sceKernelUnlockLwMutex(void*,s32);
extern s32 fpl_heap_free_bytes(void*);
s32 fpl_heap_get_stats(s32 *a, s32 *b)
{
    s32 r;
    void *m;
    s32 n;
    if (!a || a[0] != (s32)a + 1) return 0x80000100;
    m = (u8 *)a + 0x38;
    r = sceKernelLockLwMutex(m, 1, 0);
    if (r < 0) return r;
    n = fpl_heap_free_bytes(a);
    if (n < 0) {
        sceKernelUnlockLwMutex(m, 1);
        return n;
    }
    b[0] = a[11];
    b[1] = a[12];
    b[2] = 0;
    b[3] = a[13];
    b[4] = a[11];
    b[5] = 0;
    b[6] = 0;
    b[7] = a[11] - n;
    b[8] = n;
    b[9] = 0;
    sceKernelUnlockLwMutex(m, 1);
    return 0;
}
