extern s32 movie_use_decode_server;
extern s32 movie_reader_get_status(s32);
extern void movie_reader_request_stop(s32);
extern void movie_drain_avc(void *);
extern s32 movie_audio_pending_samples(s32);
extern void movie_audio_signal_stop(s32);
extern s32 sceMpegRingbufferAvailableSize(void *);
extern s32 sceKernelSetEventFlag(s32, s32);

typedef struct ObjE ObjE;
typedef struct VtE {
    s32 pad[9];
    s32 (*count)(ObjE *, s32);
} VtE;
struct ObjE {
    VtE *vt;
};

#define W(o) (*(s32 *)((u8 *)p + (o)))

s32 movie_check_playback_end(void *p) {
    s32 r;
    do {
        if (W(0x320) == 1 && W(0x324) == 0) {
            r = 3;
            break;
        }
        if (movie_reader_get_status(W(0x1b0)) == 3) {
            if (sceMpegRingbufferAvailableSize((u8 *)p + 0x84) == W(0x104)) {
                ObjE *o1 = *(ObjE **)((u8 *)p + 0x108);
                if (o1->vt->count(o1, 1) < 2048) {
                    ObjE *o2 = *(ObjE **)((u8 *)p + 0x2d8);
                    if (o2->vt->count(o2, 1) == 0) {
                        if (W(0x5c) == 1) {
                            if (movie_audio_pending_samples(W(0x2fc)) != 0) {
                                r = 3;
                                break;
                            }
                            movie_audio_signal_stop(W(0x2fc));
                        }
                        movie_drain_avc(p);
                        if (movie_use_decode_server == 0) {
                            sceKernelSetEventFlag(W(0x1a8), 3);
                        }
                        movie_reader_request_stop(W(0x1b0));
                        r = 4;
                        break;
                    }
                }
            }
        }
        r = 3;
    } while (0);
    return r;
}