extern s32 D_08AE5AE0,D_08B23A90,D_08B23A94,D_08B23A98,D_08B23A9C,D_08B23AA0,D_08B23AA4;
extern void (*adx_psp_close_all_callback)(void);
extern u8 D_08B23230[],D_08B23570[],D_08B23970[],D_08B23A70[];
extern void *memset(void *,s32,u32);
void adxf_finish(void){if(--D_08AE5AE0==0){if(adx_psp_close_all_callback)adx_psp_close_all_callback();D_08B23A98=1;D_08B23A94=-1;D_08B23AA4=0;D_08B23AA0=0;D_08B23A9C=0;D_08B23A90=0;memset(D_08B23A70,0,32);memset(D_08B23970,255,256);memset(D_08B23570,0,1024);memset(D_08B23230,0,832);}}