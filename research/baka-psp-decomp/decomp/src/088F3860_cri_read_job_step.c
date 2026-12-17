typedef struct State {
    s32 pad[3];
    s32 state;
    u8 gap[0x47];
    s8 pending;
} State;

extern s32 cri_read_job_process_cancel(State *);
extern s32 cri_read_job_open(State *);
extern s32 cri_read_job_transfer(State *);
extern s32 cri_read_job_finish_io(State *);
extern s32 validate_chunk_checksum(State *);
extern s32 decode_compressed_data_step(State *);

void cri_read_job_step(State *s) {
    if (s->pending) {
        cri_read_job_process_cancel(s);
    }
    if (s->state == 1 && !cri_read_job_open(s)) {
        goto done;
    }
    if (s->state == 2 && !cri_read_job_transfer(s)) {
        goto done;
    }
    if (s->state == 3 && !cri_read_job_finish_io(s)) {
        goto done;
    }
    if (s->state == 4 && !validate_chunk_checksum(s)) {
        goto done;
    }
    if (s->state == 5) {
        decode_compressed_data_step(s);
    }
done:
    if (s->pending) {
        cri_read_job_process_cancel(s);
    }
}
