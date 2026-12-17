extern s32 pspm_mixer_handle[];
extern s32 pspmmix_add_input(s32, s32);
extern void pspmmix_remove_input(s32, s32);
extern void pspm_set_channel_volume(void *, s32, s32);
typedef struct {
    s8 used, state, count, mode;
    s32 slots[2], args[2], bufs[2], tracks[2];
    s32 tbf[2], sj[2], pad34, volumes[2], pans[2], dev, pad4c;
} Obj;
void pspm_attach_player_to_mixer(Obj *p, s32 mode) {
    s32 values[4]; s32 i, j;
    if (!p) return; if (mode) return; if (!p->dev) return;
    p->dev = 0;
    for (i = 0; i < p->count; i++) {
        s32 *slots = p->slots;
        s32 *args = p->args;
        args[i + 4] = pspmmix_add_input(pspm_mixer_handle[mode], slots[i + 4]);
        pspm_set_channel_volume(p, i, values[i]);
        if (args[i + 4] < 0) {
            for (j = 0; j < i; j++) pspmmix_remove_input(pspm_mixer_handle[p->dev], args[i + 4]);
            p->dev = -1; return;
        }
    }
}
