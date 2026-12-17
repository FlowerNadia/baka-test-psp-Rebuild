typedef struct{u32 pad; s32 state;u8 p8[128];s32 total;u32 p8c;s32 delta,available;u8 p98[20];s32 loop;u8 pb0[8];void*decoder;u32 pbc;s32 steps;} CA;
extern s8 ahx_stream_get_state(void*);
extern void ahx_stream_reset(void*),ahx_stream_start(void*),ahx_decode_step(void*);
extern s32 ahx_stream_get_emitted_samples(void*),ahx_stream_get_input_byte_position(void*);
extern void ahx_set_loop_enabled(void*,s32);

void adxt_service_ahx(CA *p) {
    void *d = p->decoder;
    s32 i, st;

    st = ahx_stream_get_state(d);
    if (st == 0) {
        p->delta = 0;
        p->total = 0;
        ahx_stream_reset(d);
    }
    st = p->state;
    if (st == 1) {
        if (!p->loop) {
            ahx_set_loop_enabled(d, 0);
        } else {
            ahx_set_loop_enabled(d, 1);
        }
        p->total = 0;
        ahx_stream_start(d);
        p->state = 2;
    } else if (st == 2) {
        for (i = 0; i < p->steps; i++) {
            ahx_decode_step(d);
        }
        st = ahx_stream_get_emitted_samples(d);
        p->delta = st - p->total;
        p->total += p->delta;
        p->available = ahx_stream_get_input_byte_position(d);
        st = ahx_stream_get_state(d);
        if (st == 3) {
            ahx_stream_reset(d);
            p->state = 0;
        }
    }
}
