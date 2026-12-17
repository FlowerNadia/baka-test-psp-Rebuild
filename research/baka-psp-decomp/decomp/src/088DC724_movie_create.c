typedef struct {s32 w[6];u32 buf;s32 buf_size;s32 fmt;} Params;
typedef struct {
    volatile s32 f0;volatile s32 f4;s32 f8;s32 fc;s32 f10;s32 f14;s32 f18;long f1c;
    volatile s32 f20;volatile s32 f24;volatile s32 f28;s32 f2c;
    Params params;
    u32 f54;s32 f58;s32 f5c;u32 f60;s32 f64;void *f68;s32 f6c;s32 f70;s32 f74;void *f78;s32 f7c;
    u8 mpeg[0x84];
    s32 f104;s32 f108;s32 f10c;s32 f110;s32 f114;
    u8 au[0x90];
    s32 f1a8;s32 f1ac;s32 f1b0;
    u8 pad1b4[0x100];
    volatile s32 f2b4;volatile s32 f2b8;volatile s32 f2bc;
    u8 pad2c0[0x5c];
    s32 f31c;volatile s32 f320;volatile s32 f324;
} State;
extern State movie_player;
extern volatile s32 movie_player_count;
extern s32 movie_audio_channel_override,movie_audio_priority_override,movie_config[];
extern char D_08950894[],D_089508F0[],D_0895093C[],D_0895096C[],D_0895099C[],D_089509B0[],D_089509C0[],D_089509E4[],D_08950A08[],D_08950A38[],D_08950A5C[],D_08950A88[];
extern void *memset(void*,s32,u32);
extern void adx_get_service_priorities(void*),adx_get_output_config(void*);
extern s32 adx_service_threads_initialized(void);
extern s32 movie_allocation_span(State*,s32,u32,char*) __attribute__((const));
extern void movie_report_error(char*,...);
extern s32 movie_create_mpeg_decoder(State*),movie_init_atrac(State*),movie_init_frame_pool(State*),movie_create_audio_buffers_and_thread(State*);
extern s32 sjrbf_create(void*,s32,s32),movie_reader_create(s32),lsc_create(s32);
extern s32 sceMpegRingbufferQueryMemSize(s32),sceMpegRingbufferConstruct(void*,s32,void*,s32,void*,void*),sceMpegRegistStream(void*,s32,s32),sceMpegMallocAvcEsBuf(void*),sceMpegInitAu(void*,s32,void*);
extern s32 sceKernelCreateEventFlag(char*,s32,s32,void*),sceKernelCreateThread(char*,void*,s32,s32,s32,void*);
extern void movie_ring_read_packets(void),movie_decode_thread(void);

static void my_malloc_init(State *p, s32 size, u32 buf) {
    p->f60 = buf;
    p->f64 = size;
    p->f54 = buf;
    p->f58 = 0;
}

static void my_malloc(State *p, void **out, s32 size, u32 align, char *name) {
    u32 ptr;
    s32 n = movie_allocation_span(p, size, align, name);
    p->f58 += n;
    if (p->f58 > p->params.buf_size) {
        movie_report_error(D_08950A38, name);
        ptr = 0;
    } else {
        ptr = ((p->f54 + align - 1) / align) * align;
        p->f54 += n;
    }
    *out = (void *)ptr;
}

static s32 initring(State *p) {
    s32 result;
    p->f104 = p->params.w[1] / 6250;
    p->f6c = sceMpegRingbufferQueryMemSize(p->f104);
    my_malloc(p, &p->f68, p->f6c, 8, D_08950894);
    result = sceMpegRingbufferConstruct(p->mpeg + 4, p->f104, p->f68, p->f6c, movie_ring_read_packets, p);
    if (result != 0) {
        movie_report_error(D_08950A88, result);
        return -1;
    }
    return 0;
}

static s32 initavc(State *p) {
    s32 result;
    void *h = p->mpeg;
    p->f10c = sceMpegRegistStream(h, 0, 0);
    if (!p->f10c) {
        movie_report_error(D_0895093C, 0);
        return -1;
    }
    p->f114 = sceMpegMallocAvcEsBuf(h);
    if (!p->f114) {
        movie_report_error(D_0895096C, 0);
        return -1;
    }
    result = sceMpegInitAu(h, p->f114, p->au) != 0;
    if (result) {
        movie_report_error(D_08950A5C, result);
        return -1;
    }
    return 0;
}

State *movie_create(Params *arg) {
    s32 info[8], more[8];
    State *p;
    if (!movie_player_count) {
        p = &movie_player;
        memset(p, 0, sizeof(State));
        p->params = *arg;
        if (p->params.fmt != 5) {
            s32 x = p->params.w[2] + 63;
            x += ((u32)(x >> 31) >> 26);
            x = __builtin_allegrex_ins(x, 0, 0, 6);
            p->params.w[2] = x;
        }
        if (p->params.w[4] <= 0) {
            p->params.w[4] = 1;
        }
        adx_get_service_priorities(info);
        adx_get_output_config(more);
        if (adx_service_threads_initialized() == 1) {
            p->f14 = info[5];
        } else {
            p->f14 = 50;
        }
        if (movie_audio_priority_override != -1) {
            p->f1c = movie_audio_priority_override;
        } else {
            p->f18 = more[3];
        }
        if (movie_audio_channel_override == -1) {
            p->f1c = more[2];
        } else {
            p->f1c = movie_audio_channel_override;
        }
        {
            s32 x = arg->w[0];
            p->f5c = x;
            switch (x) {
                case 0:
                    p->f10 = 1;
                    break;
                default:
                    p->f10 = 2;
                    break;
            }
        }
        my_malloc_init(p, arg->buf_size, arg->buf);
        if (initring(p) != -1) {
            if (movie_create_mpeg_decoder(p) != -1) {
                if (initavc(p) != -1) {
                    if (movie_init_atrac(p) != -1) {
                        if (movie_init_frame_pool(p) != -1) {
                            if (movie_create_audio_buffers_and_thread(p) != -1) {
                                p->f7c = p->params.w[1] / 8 * p->params.w[5] * 3;
                                my_malloc(p, &p->f78, p->f7c, 64, D_089508F0);
                                {
                                    void *buf = *(void *volatile *)&p->f78;
                                    s32 size = p->f7c + ((u32)(p->f7c >> 31) >> 21);
                                    size = __builtin_allegrex_ins(size, 0, 0, 11);
                                    p->f108 = sjrbf_create(buf, size, 0);
                                }
                                if (!p->f108) {
                                    s32 size = p->f7c;
                                    size &= ~2047;
                                    movie_report_error(D_08950A08, size);
                                    goto fail;
                                }
                                p->f1b0 = movie_reader_create(p->f108);
                                if (!p->f1b0) {
                                    movie_report_error(D_089509E4, 0);
                                    goto fail;
                                }
                                p->f31c = lsc_create(p->f108);
                                if (!p->f31c) {
                                    movie_report_error(D_089509C0, 0);
                                    goto fail;
                                }
                                if (!movie_config[3]) {
                                    p->f1a8 = sceKernelCreateEventFlag(D_0895099C, 0, 0, 0);
                                    p->f1ac = sceKernelCreateThread(D_089509B0, movie_decode_thread, p->f14, 8192, 0, 0);
                                }
                                {
                                    s32 mask = ~movie_config[1];
                                    movie_player_count++;
                                    p->f2b4 = 0;
                                    p->f2bc = 0xfffff;
                                    p->f24 = mask;
                                    p->f28 = 0x7512;
                                    p->f0 = 1;
                                    p->f20 = mask;
                                    p->f2b8 = 0;
                                    p->f320 = 0;
                                    p->f324 = 0;
                                    p->f4 = 0;
                                }
                                return p;
                            }
                        }
                    }
                }
            }
        }
    }
fail:
    return 0;
}
