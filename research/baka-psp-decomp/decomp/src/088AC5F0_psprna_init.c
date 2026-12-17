extern s32 D_08ADB210;extern void *volatile D_0895D3BC;extern u8 D_08ADB240[];
extern void pspm_init(void);extern void PSPM_ReinitSj(s32,void*,u32);
void psprna_init(void){void *cb=D_0895D3BC;if(__builtin_expect(D_08ADB210==0,0)){pspm_init();PSPM_ReinitSj(32,D_08ADB240,32768);}++D_08ADB210;}