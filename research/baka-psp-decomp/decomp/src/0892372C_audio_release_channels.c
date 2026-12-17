extern s32 audio_output_channel_ids[], audio_mixer_state, audio_mixer_channel_id, audio_mixer_adpcm_scratch_ptr, audio_mixer_pcm_scratch_ptr;
extern void sceAudioChRelease(s32);

s32 audio_release_channels(void) {
    s32 v = 0x80440002;
    if (__builtin_expect(audio_mixer_state == 1, 1)) {
        sceAudioChRelease(audio_mixer_channel_id);
        sceAudioChRelease(audio_output_channel_ids[0]);
        sceAudioChRelease(audio_output_channel_ids[1]);
        sceAudioChRelease(audio_output_channel_ids[2]);
        audio_mixer_adpcm_scratch_ptr = 0;
        audio_mixer_pcm_scratch_ptr = 0;
        audio_mixer_state = 0;
        v = 0;
    }
    return v;
}