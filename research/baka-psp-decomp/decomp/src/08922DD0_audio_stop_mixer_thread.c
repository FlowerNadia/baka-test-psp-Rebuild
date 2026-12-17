extern void audio_stop_voice(s32);
extern s32 sceKernelDeleteEventFlag(s32);
extern s32 sceKernelDeleteThread(s32);
extern s32 sceKernelSetEventFlag(s32, u32);
extern s32 sceKernelWaitThreadEnd(s32, u32 *);
extern volatile s32 audio_mixer_state, audio_mixer_exit_requested;
extern s32 audio_mixer_thread_id, audio_mixer_event_id;

s32 audio_stop_mixer_thread(void) {
    s32 i;
    if (audio_mixer_state != 3) {
        return 0x80440004;
    }
    for (i = 0; i < 8; i++) {
        audio_stop_voice(i);
    }
    audio_mixer_exit_requested = 1;
    sceKernelSetEventFlag(audio_mixer_event_id, 1);
    sceKernelWaitThreadEnd(audio_mixer_thread_id, NULL);
    sceKernelDeleteThread(audio_mixer_thread_id);
    audio_mixer_exit_requested = 0;
    audio_mixer_state = 1;
    sceKernelDeleteEventFlag(audio_mixer_event_id);
    audio_mixer_event_id = -1;
    return 0;
}