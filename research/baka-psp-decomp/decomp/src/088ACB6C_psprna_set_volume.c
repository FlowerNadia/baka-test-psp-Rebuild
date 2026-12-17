typedef struct {s32 x0, channels; void *children[2]; void *handle; s32 x14[5]; s32 volume;} RNA;
extern void pspm_set_channel_volume(void *, s32, s32);
extern s32 D_0895D3C0[];

void psprna_set_volume(RNA *p, s32 v) {
    s32 i;
    s32 *q;
    s32 zero = 0;
    s32 low = -999;
    s32 t = v < zero ? v : zero;
    if (t < low) {
        t = low;
    }
    i = 0;
    p->volume = t;
    if (p->channels > 0) {
        q = &D_0895D3C0[-t];
        do {
            pspm_set_channel_volume(p->handle, i++, *q);
        } while (i < p->channels);
    }
}