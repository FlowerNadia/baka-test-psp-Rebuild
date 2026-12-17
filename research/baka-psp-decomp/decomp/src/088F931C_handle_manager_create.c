typedef struct {
    s32 size, count, used, x;
    char *data;
    s8 *flags;
    void *list;
    char work[72];
    s32 pad;
} HM;

extern char D_0895463C[];
extern char *D_08AE7A10;
extern void *cri_memset(void *, s32, s32);
extern void *cri_cs_create_lwmutex(void *, s32);

HM *handle_manager_create(s32 size, s32 n, void *buf, s32 bytes) {
    u32 aligned;
    HM *p;
    void *list;
    s32 stride;
    u32 tmp;

    D_08AE7A10 = D_0895463C;
    cri_memset(buf, 0, bytes);
    aligned = (u32)buf + 7;
    aligned = (aligned & ~7u);
    p = (HM *)aligned;
    list = cri_cs_create_lwmutex(p->work, 72);
    stride = size + 7;
    tmp = (u32)(stride >> 31) >> 29;
    stride += tmp;
    stride = __builtin_allegrex_ins(stride, 0, 0, 3);
    p->list = list;
    if (!list) {
        return NULL;
    }
    tmp = (u32)(p + 1);
    p->data = (char *)tmp;
    p->count = n;
    p->size = stride;
    tmp += (u32)(stride * n);
    p->flags = (s8 *)tmp;
    return p;
}
