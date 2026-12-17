typedef struct {
    u32 pad[6];
    u32 flags;
    s32 active;
    s32 v20, v24, v28, v2c;
    s16 v30, v32;
    u32 rest[3];
} Audio;

extern Audio audio_mixer_voices[], audio_pending_voices[];

s32 audio_stop_voice(u32 ch) {
    Audio *p = &audio_mixer_voices[ch];
    if (ch >= 8) {
        return 0x80440005;
    }
    {
        s32 active = p->active;
        Audio *q = &audio_pending_voices[ch];
        if (active) {
            u32 f = p->flags;
            q->v2c = 0;
            q->active = 0;
            p->flags = f | 0x120000;
            q->v20 = 0;
            q->v30 = 0;
            q->v32 = 0;
            q->v28 = 0;
        } else {
            p->v2c = 0;
            p->v20 = 0;
            p->v30 = 0;
            p->v32 = 0;
            p->v28 = 0;
        }
    }
    return 0;
}