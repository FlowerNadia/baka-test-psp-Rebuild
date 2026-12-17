extern s32 audio_mixer_state;
extern u8 audio_mixer_pcm_scratch[], audio_mixer_adpcm_scratch[], audio_mixer_voices[], audio_pending_voices[];
extern s32 audio_mixer_thread_id[], audio_output_channel_ids[];
extern void * volatile audio_mixer_pcm_scratch_ptr, * volatile audio_mixer_adpcm_scratch_ptr;
extern void *sceKernelMemset(void *, s32, s32);
extern s32 sceAudioChReserve(s32, s32, s32), sceAudioChRelease(s32);

typedef union{u64 w;struct{void*a,*b;}p;} Pair;
static inline __attribute__((always_inline)) Pair pair_make(void*a,void*b){Pair x;x.p.a=a;x.p.b=b;return x;}
s32 init_audio_channels(void) {
    s32 i, ch;
    s32 *base;
    s32 *slot;
    s32 *first;
    s32 *channels;
    if (audio_mixer_state) goto fail;
    audio_mixer_pcm_scratch_ptr=audio_mixer_pcm_scratch;audio_mixer_adpcm_scratch_ptr=audio_mixer_adpcm_scratch;
    sceKernelMemset(audio_mixer_voices, 0, 512);
    sceKernelMemset(audio_pending_voices, 0, 512);
    first = audio_mixer_thread_id;
    ch = sceAudioChReserve(-1, 448, 0);
    first[1] = ch;
    if (ch < 0) goto fail;
    channels = audio_output_channel_ids;
    base = first;
    for (i = 0; i < 3; i++) {
        slot = (s32 *)((i * 4) + (u32)channels);
        ch = sceAudioChReserve(-1, 256, 0);
        *slot = ch;
        if (ch < 0) {
            for (i--; i >= 0; i--) sceAudioChRelease(i);
            sceAudioChRelease(base[1]);
            goto fail;
        }
    }
    audio_mixer_state = 1;
    return 0;
fail:
    return 0x80440001;
}
