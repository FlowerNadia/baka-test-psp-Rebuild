extern char D_0894E730[], D_0894E75C[], D_0894E78C[];
void adx_report_error(const char *);
void adxt_stop_player(void *);
void adxt_dispatch_ahx_detach(void *);
void ahx_stream_init(void);
void *ahx_stream_create(void *, s32, void *, void *, s32);
void adx_service_lock_type_1(void);
void adx_service_unlock_type_1(void);
void adxt_detach_ahx_impl(void);
void adxt_service_ahx(void);
void adxt_ahx_set_flag_0c(void);
void ahx_stream_set_input(void);
void ahx_stream_set_key_bytes(void);
void adxt_ahx_set_word_34(void);
void ahx_stream_set_pcm_callback(void *, s32, s32);

extern void (*adxt_ahx_detach_callback)(void);
extern void (*adxt_ahx_service_callback)(void);
extern void (*adxb_ahx_handle_callback)(void);
extern void (*adxt_ahx_input_callback)(void);
extern void (*adxb_ahx_header_key_callback)(void);
extern void (*adxb_ahx_sample_limit_callback)(void);
extern void (*D_08AE5A98)(void *, s32, s32);

#define P(p, n) (*(void **)((u8 *)(p) + (n)))
#define W(p, n) (*(s32 *)((u8 *)(p) + (n)))

void adxt_attach_ahx(void *a, void *b, s32 size) {
    void *cfg, *state, *dec;

    if (!a || !b) {
        adx_report_error(D_0894E78C);
        return;
    }
    if (size < 0x1800) {
        adx_report_error(D_0894E730);
        return;
    }
    adxt_stop_player(a);
    adxt_dispatch_ahx_detach(a);
    ahx_stream_init();
    cfg = P(a, 4);
    state = P(cfg, 4);
    dec = ahx_stream_create(P(a, 16), 1, (u8 *)a + 24, b, size);
    if (!dec) {
        adx_report_error(D_0894E75C);
        return;
    }
    adx_service_lock_type_1();
    P(state, 0xB8) = dec;
    adxt_ahx_detach_callback = adxt_detach_ahx_impl;
    adxt_ahx_service_callback = adxt_service_ahx;
    adxb_ahx_handle_callback = adxt_ahx_set_flag_0c;
    adxb_ahx_sample_limit_callback = adxt_ahx_set_word_34;
    adxt_ahx_input_callback = ahx_stream_set_input;
    adxb_ahx_header_key_callback = ahx_stream_set_key_bytes;
    D_08AE5A98 = ahx_stream_set_pcm_callback;
    ahx_stream_set_pcm_callback(dec, W(cfg, 0x58), W(cfg, 0x5C));
    adx_service_unlock_type_1();
}
