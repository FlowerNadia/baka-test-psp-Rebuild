extern s32 movie_get_status(void*);
extern void movie_report_error(const char*,s32);
extern void movie_reader_start(s32);
extern void movie_audio_reset(s32);
extern s32 sceKernelStartThread(s32,u32,void*);
extern char D_08951300[];
extern s32 movie_use_decode_server;
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void movie_start_reader(void *p) {
    s32 state = movie_get_status(p);
    if ((state != 0) & (state != 3)) {
        movie_report_error(D_08951300, state);
        return;
    }
    F(p, s32, 0x320) = 0;
    F(p, s32, 0x324) = 0;
    movie_reader_start(F(p, s32, 0x1b0));
    if (F(p, s32, 0x5c) == 1) {
        movie_audio_reset(F(p, s32, 0x2fc));
        sceKernelStartThread(F(p, s32, 0x2f4), 4, (u8*)p + 0x2fc);
    }
    if (!movie_use_decode_server) {
        sceKernelStartThread(F(p, s32, 0x1ac), 4, &p);
    }
    {
        s32 n = F(p, s32, 0x20);
        F(p, s32, 0x2d4) = 0;
        F(p, s32, 0x2e4) = 0;
        F(p, s32, 0x2e8) = 0;
        F(p, s32, 0x30c) = 0;
        F(p, s32, 0x310) = 1;
        F(p, s32, 0x4) = 1;
        F(p, s32, 0x24) = n;
        F(p, s32, 0x318) = n;
    }
}
