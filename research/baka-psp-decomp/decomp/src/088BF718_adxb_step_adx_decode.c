typedef struct AudioObj {
    u8 pad0[4];
    s32 state;
    void *handle;
    u8 padc[2];
    s8 channels;
    u8 padf[0x68 - 0xf];
    s32 v68, v6c, v70;
    u8 pad74[4];
    s32 (*get)(void *, s32 *, s32 *, s32 *);
    void *getarg;
    void (*done)(void *, s32, s32);
    void *donearg;
    u8 pad88[8];
    s32 count, pos;
} AudioObj;

extern void adx_decode_job_execute(void *);
extern s32 adx_decode_job_get_state(void *);
extern void adxb_finish_block_output(AudioObj *);
extern void adx_decode_job_acknowledge(void *);
extern void adxb_prepare_and_submit_blocks(AudioObj *);

void adxb_step_adx_decode(AudioObj *p) {
    s32 r;
    if (p->state == 1) {
        if (adx_decode_job_get_state(p->handle) == 0) {
            p->get(p->getarg, &p->v68, &p->v6c, &p->v70);
            adxb_prepare_and_submit_blocks(p);
            p->state = 2;
        }
    }
    if (p->state == 2) {
        adx_decode_job_execute(p->handle);
        r = adx_decode_job_get_state(p->handle);
        if (r == 3) {
            adxb_finish_block_output(p);
            adx_decode_job_acknowledge(p->handle);
            p->done(p->donearg, p->pos, p->count);
            p->state = r;
        }
    }
}
