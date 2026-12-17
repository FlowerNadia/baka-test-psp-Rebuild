extern s32 pspm_output_handle[], D_08AE4584;
extern s32 D_08AE4580;
extern void *volatile D_0895E458;
extern char pspm_players[];
extern void pspmout_start(s32);
extern void pspm_common_init(void);
extern void pspmout_init(void);
extern void pspmmix_init(void);
extern void pspm_resampler_init(void);
extern void pspm_buffer_pool_init(void);
extern void pspm_create_output_mixer(s32);
extern void memset(void *, s32, s32);

void pspm_init(void) {
    s32 cnt = *(volatile s32 *)&D_08AE4580;
    void *ver = D_0895E458;
    if (!cnt) {
        pspm_common_init();
        pspmout_init();
        pspmmix_init();
        pspm_resampler_init();
        pspm_buffer_pool_init();
        pspm_create_output_mixer(0);
        pspmout_start(pspm_output_handle[D_08AE4584]);
        memset(pspm_players, 0, 0xA00);
    }
    D_08AE4580++;
}
