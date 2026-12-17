typedef struct {
    u32 a;
    u32 start;
    u32 current;
} GuCtx;
extern GuCtx *D_08AE9C88;

u32 gu_get_memory_aligned(s32 align, s32 size)
{
    u32 *p = (u32 *)D_08AE9C88->current;
    u32 ret = (((u32)p + 7) | (align - 1)) + 1;
    u32 next, hi, lo;
    size = (size + 3) & ~3;
    next = ret + size;
    hi = (16 << 24) | (((next >> 24) & 0xf) << 16);
    lo = (8 << 24) | (next & 0xffffff);
    p[1] = lo;
    D_08AE9C88->current = next;
    p[0] = hi;
    return ret;
}