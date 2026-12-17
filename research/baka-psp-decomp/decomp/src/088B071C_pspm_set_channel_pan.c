typedef struct {s32 pad[4];s32 handles[7];} Sub;
typedef struct {s32 p[3];Sub sub;s32 volume;s32 p3c;s32 pans[2];s32 index;} Audio;
extern u32 D_0895E3DC[];
extern void *pspm_mixer_handle[];
void pspmmix_set_input_gain(void*,s32,s32,s32);

void pspm_set_channel_pan(Audio *p, s32 ch, s32 pan) {
    s32 l, r;
    if (p != NULL) {
        Sub *s;
        r = 0;
        if (pan < -14) {
            l = p->volume;
            p->pans[ch] = -15;
        } else {
            l = 0;
            if (pan >= 15) {
                r = p->volume;
                p->pans[ch] = 15;
            } else {
                s32 vol = p->volume;
                s32 n;
                n = (vol * D_0895E3DC[pan + 15] * 10) / 255;
                l = n / 10 + (n % 10 >= 5);
                n = (vol * D_0895E3DC[15 - pan] * 10) / 255;
                r = n / 10 + (n % 10 >= 5);
                p->pans[ch] = pan;
            }
        }
        s = &p->sub;
        pspmmix_set_input_gain(pspm_mixer_handle[p->index], s->handles[ch], 0, l);
        pspmmix_set_input_gain(pspm_mixer_handle[p->index], s->handles[ch], 1, r);
    }
}
