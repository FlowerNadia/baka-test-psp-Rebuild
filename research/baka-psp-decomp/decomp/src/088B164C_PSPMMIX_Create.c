typedef struct {
    s8 active;
    s8 flag;
    s8 port;
    s8 pad;
    u8 gap[0x84];
    void *sj[2];
} PspMmix;

extern PspMmix pspmmix_instance[1];

PspMmix *PSPMMIX_Create(s32 port, s32 nch, void **sj) {
    s32 i;
    PspMmix *p;

    if (sj == NULL) {
        return NULL;
    }
    p = NULL;
    for (i = 0; i < 1; i++) {
        if (pspmmix_instance[i].active == 0) {
            p = &pspmmix_instance[i];
            break;
        }
    }
    if (p == NULL) {
        return NULL;
    }
    p->port = port;
    p->sj[0] = sj[0];
    p->sj[1] = sj[1];
    p->active = 1;
    p->flag = 0;
    return p;
}