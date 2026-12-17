typedef struct { s32 x[16]; } Slot;
extern Slot audio_mixer_voices[];
s32 audio_get_voice_remaining_bytes(u32 i, s32 *out) {
    Slot *p;
    if (i >= 8) return 0x80440005;
    if (!out) return 0x8044000C;
    p = &audio_mixer_voices[i];
    if (p->x[7] && !(p->x[6] & 0x400)) {
        *out = p->x[1] - p->x[8];
    } else {
        *out = 0;
    }
    return 0;
}
