typedef struct {
    s8 used;
    s8 state;
    s8 count;
    s8 mode;
    void *slots[2];
    void *args[2];
    void *bufs[2];
    s32 tracks[2];
    void *tbf[2];
    void *sj[2];
    s32 pad34;
    s32 volumes[2];
    s32 pans[2];
    s32 dev;
    s32 pad4c;
} Obj;

extern Obj pspm_players[32];
extern s32 D_08AE4584;
extern char D_0894BFF0[];
extern char D_0894C024[];
extern char D_0894C050[];
extern char D_0894C080[];
extern char D_0894C0B0[];
extern char D_0894C0E0[];

extern void pspm_enter_critical(void);
extern void pspm_leave_critical(void);
extern void pspm_report_error(const char *);
extern void pspm_destroy_player(Obj *);
extern void *pspm_resampler_create(void);
extern void *pspm_acquire_buffer_slot(void);
extern void *pspm_get_buffer_slot_data(void *);
extern void *sjrbf_create(void *, s32, s32);
extern void pspm_resampler_set_output(void *, void *);
extern void pspm_resampler_set_input(void *, void *);
extern void pspm_attach_player_to_mixer(Obj *, s32);
extern void pspm_set_active_channels(Obj *, s32);
extern void pspm_set_channel_volume(Obj *, s32, s32);
extern void pspm_set_sample_rate(Obj *, s32);

Obj *pspm_create_player(s32 core_no, s32 maxnch, void **args) {
    Obj *p;
    Obj *ret;
    s32 i;
    s32 ch;
    if (core_no != 0) {
        pspm_report_error(D_0894C0E0);
        return NULL;
    }
    if (maxnch < 0) {
        pspm_report_error(D_0894BFF0);
        return NULL;
    }
    pspm_enter_critical();
    p = NULL;
    for (i = 0; i < 32; i++) {
        if (pspm_players[i].used == 0) {
            p = &pspm_players[i];
            break;
        }
    }
    ret = p;
    if (p == NULL) {
        goto unlock;
    }
    ch = 0;
    if (maxnch > 0) {
        void **pargs;
        void **slots;
        slots = p->slots;
        pargs = p->args;
        for (; ch < maxnch; ch++) {
            void *tmp;
            tmp = pspm_resampler_create();
            slots[ch] = tmp;
            if (tmp == NULL) {
                pspm_report_error(D_0894C0B0);
                pspm_destroy_player(p);
                ret = NULL;
                goto unlock;
            }
            tmp = pspm_acquire_buffer_slot();
            slots[ch + 8] = tmp;
            if (tmp == NULL) {
                pspm_report_error(D_0894C080);
                pspm_destroy_player(p);
                ret = NULL;
                goto unlock;
            }
            tmp = pspm_get_buffer_slot_data(tmp);
            pargs[ch + 8] = tmp;
            if (tmp == NULL) {
                pspm_report_error(D_0894C050);
                ret = NULL;
                goto unlock;
            }
            tmp = sjrbf_create(tmp, 0x400, 0);
            slots[ch + 4] = tmp;
            if (tmp == NULL) {
                pspm_report_error(D_0894C024);
                pspm_destroy_player(p);
                ret = NULL;
                goto unlock;
            }
            pspm_resampler_set_output(slots[ch], tmp);
            {
                void *s = slots[ch];
                void *a = args[ch];
                pargs[ch] = a;
                pspm_resampler_set_input(s, a);
            }
        }
    }
    p->count = maxnch;
    p->dev = -1;
    if (D_08AE4584 == 1) {
        pspm_attach_player_to_mixer(p, 1);
    } else {
        pspm_attach_player_to_mixer(p, D_08AE4584);
    }
    pspm_set_active_channels(p, p->count);
    for (ch = 0; ch < p->count; ch++) {
        pspm_set_channel_volume(p, ch, 255);
    }
    pspm_set_sample_rate(p, 0xAC44);
    p->used = 1;
    p->state = 0;
unlock:
    pspm_leave_critical();
    return ret;
}