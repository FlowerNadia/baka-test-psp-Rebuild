typedef struct {
    void *a;
    void *b;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u32 base;
    s32 step;
    u64 *ta;
    u64 *tb;
} Sum;

extern s32 cpk_itoc_cache_boundary_row(s32, s32) __attribute__((const));
extern u32 cri_utf_get_u16(void *, s32, s32);
extern u32 cri_utf_get_u32(void *, s32, s32);

u64 cpk_itoc_sum_offsets_cached(Sum *p, s32 a, s32 b, u16 align) {
    u32 mask = (u16)(align - 1);
    u32 inv = ~mask;
    u64 sum = p->base;
    s32 adj = (p->step == 1);
    s32 start;
    s32 i;

    if (p->ta != NULL && a != 0 && a >= p->step - 1) {
        start = cpk_itoc_cache_boundary_row(p->step, a);
        sum += *(p->ta + start / p->step - adj);
    } else {
        start = 0;
    }
    for (i = start; i < a; i++) {
        sum += (cri_utf_get_u16(p->a, i, 1) + mask) & inv;
    }

    start = 0;
    if (p->tb != NULL && b != 0 && b >= p->step - 1) {
        start = cpk_itoc_cache_boundary_row(p->step, b);
        sum += *(p->tb + start / p->step - adj);
    } else {
        start = 0;
    }
    for (i = start; i < b; i++) {
        sum += (cri_utf_get_u32(p->b, i, 1) + mask) & inv;
    }

    return sum;
}