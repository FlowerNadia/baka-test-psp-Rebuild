typedef struct { u8 pad[0x1C]; s32 active; u8 pad2[0x20]; } AudioCh;
extern AudioCh audio_mixer_voices[8];
extern s32 audio_mixer_event_id;
s32 sceKernelSetEventFlag(s32, u32);
s32 audio_resume_voice(u32 ch)
{
    if (ch >= 8) return 0x80440005;
    if (audio_mixer_voices[ch].active == 0) {
        audio_mixer_voices[ch].active = 1;
        sceKernelSetEventFlag(audio_mixer_event_id, 1);
    }
    return 0;
}
