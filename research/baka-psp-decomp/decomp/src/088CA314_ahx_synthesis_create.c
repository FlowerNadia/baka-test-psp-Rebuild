typedef struct {
    s8 flag;
    volatile s32 pos[2];
    s16 *n;
    void *param;
} Buf4;
extern s16 *ahx_aligned_synthesis_matrix;
extern void *ahx_aligned_synthesis_window;
extern void *memset(void *, s32, u32);

Buf4 *ahx_synthesis_create(Buf4 *p, s32 size) {
    memset(p, 0, size);
    p->pos[0] = 64;
    p->param = ahx_aligned_synthesis_window;
    p->n = ahx_aligned_synthesis_matrix;
    p->flag = 1;
    p->pos[1] = 64;
    return p;
}