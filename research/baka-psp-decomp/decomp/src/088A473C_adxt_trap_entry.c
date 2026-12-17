typedef struct Stream Stream;
typedef struct {
    s32 data;
    s32 size;
} Block;
typedef struct {
    u8 pad[0x14];
    void (*reset)(Stream *);
    void (*get)(Stream *, s32, s32, Block *);
    void *unused;
    void (*done)(Stream *, s32, Block *);
} StreamOps;
struct Stream {
    StreamOps *ops;
};
typedef struct {
    u8 pad0[2];
    s8 kind;
    u8 pad3;
    void *codec;
    u8 pad8[12];
    Stream *stream;
    u8 pad18[0x34];
    s32 counter;
    s32 need;
    u8 pad54[0x18];
    s8 flag;
    u8 pad6d[0x23];
    s32 remaining;
} AudioEntry;

extern s32 adxsjd_get_loop_start_sample(void *);
extern s32 adxsjd_get_loop_start_byte(void *);
extern s32 adxsjd_get_loop_end_sample(void *);
extern void adxsjd_set_segment_samples(void *, s32);
extern void adxsjd_set_sample_limit(void *, s32);
extern void adxsjd_set_segment_bytes(void *, s32);
extern void adxsjd_set_sample_position(void *, s32);
extern void adxsjd_restore_history_and_key(void *);
extern void adx_report_error(char *);
extern char D_0894A7AC[];

void adxt_trap_entry(AudioEntry *adxt) {
    Block block;
    void *codec = adxt->codec;
    Stream *stream = adxt->stream;
    s32 start = adxsjd_get_loop_start_sample(codec);
    s32 offset = adxsjd_get_loop_start_byte(codec);
    s32 end = adxsjd_get_loop_end_sample(codec);

    if ((adxt->kind == 2 || adxt->kind == 3) && adxt->flag == 0) {
        adxsjd_set_sample_limit(adxt->codec, -1);
        return;
    }

    stream->ops->get(stream, 1, adxt->need, &block);
    if (block.size < adxt->need) {
        adx_report_error(D_0894A7AC);
    }
    stream->ops->done(stream, 0, &block);

    adxsjd_set_segment_samples(codec, 0);
    adxt->remaining = end - start;
    adxsjd_set_sample_limit(codec, end - start);
    adxsjd_set_segment_bytes(codec, offset);
    adxsjd_set_sample_position(codec, start);

    if (adxt->kind == 2) {
        stream->ops->reset(stream);
        stream->ops->get(stream, 1, offset, &block);
        stream->ops->done(stream, 0, &block);
    }
    adxsjd_restore_history_and_key(codec);
    adxt->counter++;
}
