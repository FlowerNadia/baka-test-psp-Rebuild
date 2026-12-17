typedef struct Obj4 {
    u8 pad0;
    s8 state, kind;
    u8 pad3;
    void *handle;
    void *resource;
} Obj4;
extern s32 adxstmf_get_state(void *);
extern s32 adxt_GetStat(Obj4 *);
extern void adxsjd_call_ahx_callback(void *);

void adxt_poll_ahx_callback(Obj4 *a) {
    s32 st;
    if (a->resource == NULL) return;
    st = adxt_GetStat(a);
    if (st == 0) return;
    st = a->kind;
    switch (st) {
    case 0:
    case 1:
        st = adxstmf_get_state(a->resource);
        if (st != 3) return;
    case 2:
        adxsjd_call_ahx_callback(a->handle);
        return;
    case 3:
    case 4:
        return;
    }
}