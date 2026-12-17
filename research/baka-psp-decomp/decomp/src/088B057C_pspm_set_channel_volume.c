typedef struct {
    s32 pad[4];
    s32 handles[7];
} Sub;

typedef struct {
    s8 pad0[3];
    s8 mode;
    s32 pad4[2];
    Sub sub;
    s32 volumes[2];
    s32 pans[2];
    s32 index;
} Audio;

extern u32 D_0895E3DC[];
extern void *pspm_mixer_handle[];
void pspmmix_set_input_gain(void *, s32, s32, s32);

void pspm_set_channel_volume(Audio *p, s32 ch, s32 volume) {
    if (p != NULL) {
        Sub *s = &p->sub;
        s32 pan_ch = ch;
        s32 pan, n, l, r;
        s32 *vols;

        if (p->mode != 2) {
            pan_ch = 0;
        }
        pan = p->pans[pan_ch];

        n = (volume * D_0895E3DC[pan + 15] * 10) / 255;
        l = n / 10 + (n % 10 >= 5);
        n = (volume * D_0895E3DC[15 - pan] * 10) / 255;
        r = n / 10 + (n % 10 >= 5);

        pspmmix_set_input_gain(pspm_mixer_handle[p->index], s->handles[ch], 0, l);
        pspmmix_set_input_gain(pspm_mixer_handle[p->index], s->handles[ch], 1, r);
        vols = p->volumes;
        vols[ch] = volume;
    }
}