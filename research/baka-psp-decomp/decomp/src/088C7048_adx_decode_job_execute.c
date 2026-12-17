typedef struct {
    s32 a, b, c, state, result, kind;
    s8 *v18;
    s32 v1c;
    s16 *v20;
    s16 *v24;
    s16 v28[2];
    s16 v2c[2];
    s16 v30, v32;
    u16 v34;
    s16 v36, v38;
} P;

extern s32 adx_decode_keyed_mono_blocks(s8 *, s32, s16 *, s16 *, s16, s16, u16 *, s16, s16);
extern s32 adx_dispatch_stereo_decode(s8 *, s32, s16 *, s16 *, s16 *, s16 *, s16, s16, u16 *, s16, s16);
extern s32 adx_odd_block_flag;

void adx_decode_job_execute(P *p) {
    if (p->state == 1) {
        p->state = 2;
    }
    if (p->state == 2) {
        if (p->kind == 1) {
            p->result = adx_decode_keyed_mono_blocks(p->v18, p->v1c, p->v20, p->v28, p->v30, p->v32, &p->v34, p->v36, p->v38);
        } else {
            s32 r = adx_dispatch_stereo_decode(p->v18, p->v1c, p->v20, p->v28, p->v24, p->v2c, p->v30, p->v32, &p->v34, p->v36, p->v38);
            p->result = r;
            if (r % 2 == 1) {
                adx_odd_block_flag = 1;
            }
        }
        p->state = 3;
    }
}