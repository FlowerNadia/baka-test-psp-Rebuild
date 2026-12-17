typedef struct { s32 thid; s32 pad; s32 prio; } WaveThread;
extern char D_089507CC[], D_089507DC[];
extern volatile s32 audio_mixer_state;
extern volatile s32 audio_mixer_exit_requested;
extern s32 audio_mixer_event_id;
extern WaveThread audio_mixer_thread_id;
extern s32 audio_mixer_thread_entry(s32, void *);
extern s32 sceKernelCreateEventFlag(char *, s32, s32, void *);
extern s32 sceKernelCreateThread(char *, s32 (*)(s32, void *), s32, s32, s32, void *);
extern s32 sceKernelStartThread(s32, s32, void *);
extern s32 sceKernelDelayThread(s32);
extern s32 sceKernelDeleteEventFlag(s32);

s32 audio_start_mixer_thread(s32 prio) {
    s32 evf;
    s32 thid;
    s32 err;
    WaveThread *t;

    if (audio_mixer_state != 1) {
        return 0x80440003;
    }
    evf = sceKernelCreateEventFlag(D_089507CC, 0x200, 0, 0);
    audio_mixer_event_id = evf;
    if (evf < 0) {
        return evf;
    }
    audio_mixer_exit_requested = 0;
    t = &audio_mixer_thread_id;
    thid = sceKernelCreateThread(D_089507DC, audio_mixer_thread_entry, prio, 0x200, 0, 0);
    t->thid = thid;
    if (thid < 0) {
        if (thid == (s32)0x80020193) {
            err = 0x80440012;
        } else {
            err = 0x80440003;
        }
        goto fail;
    }
    t->prio = prio;
    err = 0x80440003;
    if (sceKernelStartThread(thid, 12, t) == 0) {
        sceKernelDelayThread(10000);
        err = 0;
        audio_mixer_state = 3;
    } else {
fail:
        sceKernelDeleteEventFlag(audio_mixer_event_id);
        audio_mixer_event_id = -1;
    }
    return err;
}