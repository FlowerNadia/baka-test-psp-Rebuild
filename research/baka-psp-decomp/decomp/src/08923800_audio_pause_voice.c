typedef struct {
    u32 pad[6];
    u32 flags;
    s32 active;
    u32 rest[8];
} Audio;
extern Audio audio_mixer_voices[8], audio_pending_voices[8];

s32 audio_pause_voice(u32 ch) {
    if (ch >= 8) {
        return 0x80440005;
    }
    if (audio_mixer_voices[ch].active != 0) {
        audio_pending_voices[ch].active = 0;
        audio_mixer_voices[ch].flags |= 0x140000;
    }
    return 0;
}
