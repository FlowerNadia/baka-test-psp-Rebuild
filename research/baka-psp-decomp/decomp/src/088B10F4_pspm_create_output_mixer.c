extern void *D_08AE4588;
extern void *pspm_output_handle[], *pspm_mixer_handle[], *D_08B1ACA4[][2];
extern char D_0894C138[], D_0894C16C[], D_0894C19C[];
extern void *pspmout_create(void *), *pspmout_get_channel_queue(void *, s32), *PSPMMIX_Create(s32, s32, void *);
extern void pspm_report_error(char *), pspmmix_stop(void *), pspmmix_destroy(void *), pspmout_destroy(void *), pspmmix_start(void *);
extern void pspm_fill_output_callback(void);
extern void pspmout_set_callback(void *, void (*)(void), s32);

void pspm_create_output_mixer(s32 id) {
    s32 i;

    pspm_output_handle[id] = pspmout_create(D_08AE4588);
    if (pspm_output_handle[id] == 0) {
        pspm_report_error(D_0894C138);
        return;
    }
    for (i = 0; i < 2; i++) {
        D_08B1ACA4[id][i] = pspmout_get_channel_queue(pspm_output_handle[id], i);
        if (D_08B1ACA4[id][i] == 0) {
            pspm_report_error(D_0894C16C);
            pspmmix_stop(pspm_mixer_handle[id]);
            pspmout_set_callback(pspm_output_handle[id], 0, id);
            pspmmix_destroy(pspm_mixer_handle[id]);
            pspmout_destroy(pspm_output_handle[id]);
            return;
        }
    }
    pspm_mixer_handle[id] = PSPMMIX_Create(id, 2, D_08B1ACA4[id]);
    if (pspm_mixer_handle[id] == 0) {
        pspm_report_error(D_0894C19C);
        pspmmix_stop(pspm_mixer_handle[id]);
        pspmout_set_callback(pspm_output_handle[id], 0, id);
        pspmmix_destroy(pspm_mixer_handle[id]);
        pspmout_destroy(pspm_output_handle[id]);
        return;
    }
    pspmout_set_callback(pspm_output_handle[id], pspm_fill_output_callback, id);
    pspmmix_start(pspm_mixer_handle[id]);
}
