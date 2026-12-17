typedef struct Bigint {struct Bigint *next;s32 k,maxwds,sign,wds;u32 x[1];} Bigint;
typedef struct {u8 pad[0x4c];Bigint **freelist;} Reent;
extern void *libc_calloc_r(Reent*,s32,s32);

Bigint *decimal_bigint_alloc(Reent *r0, s32 k0) {
    s32 k = k0;
    Reent *r = r0;
    Bigint *rv;
    Bigint **list = r->freelist;
    s32 n;
    u32 size;
    volatile struct { Reent *r; s32 k, n; } saved;
    if (!list) {
        saved.k = k;
        saved.r = r;
        rv = libc_calloc_r(r, 4, 16);
        r = saved.r;
        list = (Bigint **)rv;
        r->freelist = (Bigint **)rv;
        k = saved.k;
        if (!list) goto fail;
    }
    if ((rv = list[k]) != 0) {
        list[k] = rv->next;
        rv->wds = 0;
        rv->sign = 0;
        goto done;
    }
    n = 1 << k;
    saved.k = k;
    size = n - 1;
    saved.n = n;
    rv = libc_calloc_r(r, 1, sizeof(Bigint) + sizeof(u32) * size);
    k = saved.k;
    n = saved.n;
    if (rv) {
        rv->k = k;
        rv->maxwds = n;
        rv->wds = 0;
        rv->sign = 0;
        goto done;
    }
fail:
    return 0;
done:
    return rv;
}