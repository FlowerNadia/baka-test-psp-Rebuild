extern volatile s32 D_08AE5AB4;extern s32 D_08AE5AAC;
void adx_release_runtime_ref(void){D_08AE5AB4--;if(D_08AE5AB4==0)D_08AE5AAC=0;}
void adx_acquire_runtime_ref(void){D_08AE5AB4++;if(D_08AE5AB4!=1)return;D_08AE5AAC=0;}
extern void wave_output_pcm16(void*),process_biased_u8_pcm_output(void*),wave_output_split_byte_pcm16(void*);
void wave_dispatch_pcm_output(void*p){switch(*(s16*)((char*)p+0x9c)){case 0:wave_output_pcm16(p);break;case 1:process_biased_u8_pcm_output(p);break;case 2:wave_output_split_byte_pcm16(p);break;}}
extern char D_0894DE8C[],D_0894DE94[];
extern s32 libc_memcmp(void*,void*,s32);
s32 wave_has_riff_header(void*p){s32 r;if(libc_memcmp(p,D_0894DE8C,4))r=0;else{r=1;if(libc_memcmp((char*)p+8,D_0894DE94,4))r=0;}return r;}