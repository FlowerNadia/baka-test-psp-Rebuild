/* identical to adx_release_runtime_ref (matched), with its names changed by decompdecomp */
extern volatile s32 sj_runtime_refcount;extern s32 D_08AE5ED8;
void sj_release_runtime_ref(void){sj_runtime_refcount--;if(sj_runtime_refcount==0)D_08AE5ED8=0;}
void adx_acquire_runtime_ref(void){sj_runtime_refcount++;if(sj_runtime_refcount!=1)return;D_08AE5ED8=0;}
extern void wave_output_pcm16(void*),process_biased_u8_pcm_output(void*),wave_output_split_byte_pcm16(void*);
void wave_dispatch_pcm_output(void*p){switch(*(s16*)((char*)p+0x9c)){case 0:wave_output_pcm16(p);break;case 1:process_biased_u8_pcm_output(p);break;case 2:wave_output_split_byte_pcm16(p);break;}}
extern char D_0894DE8C[],D_0894DE94[];
extern s32 libc_memcmp(void*,void*,s32);
s32 wave_has_riff_header(void*p){s32 r;if(libc_memcmp(p,D_0894DE8C,4))r=0;else{r=1;if(libc_memcmp((char*)p+8,D_0894DE94,4))r=0;}return r;}